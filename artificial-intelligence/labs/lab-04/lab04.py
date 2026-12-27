"""CS367 Lab 04: grade Bayesian network, Naive Bayes, and dependent grades.

Run with: python3 lab04.py
Only the Python standard library is required.
The input CSV contains synthetic grades and qualification labels.
"""

from collections import Counter, defaultdict
import csv
from itertools import product
import math
from pathlib import Path
import random
from statistics import mean, stdev


HERE = Path(__file__).resolve().parent
INPUT = HERE / "sample_grades.csv"
COURSES = ("EC100", "EC160", "IT101", "IT161", "MA101", "PH100", "PH160", "HS101")
GRADES = ("AA", "AB", "BB", "BC", "CC", "CD", "DD", "F")
CLASSES = ("n", "y")
ALPHA = 1  # Laplace smoothing: add one to every possible outcome count.


def read_data():
    with INPUT.open(newline="") as stream:
        reader = csv.DictReader(stream)
        assert tuple(reader.fieldnames or ()) == (*COURSES, "QP")
        rows = list(reader)
    for row in rows:
        assert all(row[column] in GRADES for column in COURSES)
        assert row["QP"] in CLASSES
    return rows


def mutual_information(rows, first, second):
    """Empirical I(first; second), measured in bits."""
    n = len(rows)
    first_counts = Counter(row[first] for row in rows)
    second_counts = Counter(row[second] for row in rows)
    joint_counts = Counter((row[first], row[second]) for row in rows)
    return sum(
        (count / n) * math.log2((count * n) / (first_counts[a] * second_counts[b]))
        for (a, b), count in joint_counts.items()
    )


def conditional_mutual_information(rows, first, second):
    """Empirical I(first; second | QP), weighted by class frequency."""
    total = 0.0
    for label in CLASSES:
        part = [row for row in rows if row["QP"] == label]
        if part:
            total += len(part) / len(rows) * mutual_information(part, first, second)
    return total


def learn_tree(rows, conditional=False):
    """Learn a maximum-weight tree, then direct its edges away from EC100.

    Plain mutual information gives the course-only Bayesian network.
    Conditional mutual information gives the TAN grade dependencies.
    A tree limits every course to one grade parent, which keeps CPTs small.
    """
    score = conditional_mutual_information if conditional else mutual_information
    candidates = sorted(
        ((-score(rows, a, b), a, b) for i, a in enumerate(COURSES) for b in COURSES[i + 1 :]),
        key=lambda item: (item[0], item[1], item[2]),
    )
    # Kruskal's algorithm: start with separate nodes, then add the strongest
    # edge that connects two currently separate groups. This prevents cycles.
    leader = {course: course for course in COURSES}

    def find(node):
        while leader[node] != node:
            node = leader[node]
        return node

    adjacency = {course: [] for course in COURSES}
    weights = {}
    for negative_weight, a, b in candidates:
        ra, rb = find(a), find(b)
        if ra == rb:
            continue
        leader[ra] = rb
        adjacency[a].append(b)
        adjacency[b].append(a)
        weights[frozenset((a, b))] = -negative_weight
        if len(weights) == len(COURSES) - 1:
            break

    parents = {COURSES[0]: None}
    queue = [COURSES[0]]
    for node in queue:
        for neighbor in sorted(adjacency[node]):
            if neighbor not in parents:
                parents[neighbor] = node
                queue.append(neighbor)
    edges = [(parents[node], node, weights[frozenset((parents[node], node))])
             for node in COURSES[1:]]
    assert len(parents) == len(COURSES)
    return parents, edges


def categorical_probability(rows, outcome_column, outcome, conditions, categories):
    """P(outcome | conditions) from counts, with Laplace smoothing."""
    matching = [row for row in rows if all(row[column] == value for column, value in conditions.items())]
    count = sum(row[outcome_column] == outcome for row in matching)
    return (count + ALPHA) / (len(matching) + ALPHA * len(categories)), count, len(matching)


class CourseNetwork:
    def __init__(self, rows):
        self.rows = rows
        self.parents, self.edges = learn_tree(rows)
        self.tables = {}
        for course in COURSES:
            parent = self.parents[course]
            counts = defaultdict(Counter)
            totals = Counter()
            for row in rows:
                key = row[parent] if parent else None
                counts[key][row[course]] += 1
                totals[key] += 1
            self.tables[course] = (counts, totals)

    def probability(self, course, grade, assignment):
        parent = self.parents[course]
        key = assignment[parent] if parent else None
        counts, totals = self.tables[course]
        return (counts[key][grade] + ALPHA) / (totals[key] + ALPHA * len(GRADES))

    def query(self, target, evidence):
        """Exact inference: sum joint probabilities over unobserved courses."""
        assert target not in evidence and set(evidence) <= set(COURSES)
        unknown = [course for course in COURSES if course not in evidence]
        totals = Counter()
        for values in product(GRADES, repeat=len(unknown)):
            assignment = dict(evidence)
            assignment.update(zip(unknown, values))
            joint = math.prod(self.probability(course, assignment[course], assignment)
                              for course in COURSES)
            totals[assignment[target]] += joint
        denominator = sum(totals.values())
        return {grade: totals[grade] / denominator for grade in GRADES}

    def export_cpts(self):
        with (HERE / "course_cpts.csv").open("w", newline="") as stream:
            writer = csv.writer(stream)
            writer.writerow(("course", "grade_parent", "parent_grade", "course_grade",
                             "count", "parent_total", "probability"))
            for course in COURSES:
                parent = self.parents[course]
                for parent_grade in (GRADES if parent else (None,)):
                    conditions = {parent: parent_grade} if parent else {}
                    for grade in GRADES:
                        probability, count, total = categorical_probability(
                            self.rows, course, grade, conditions, GRADES)
                        writer.writerow((course, parent or "", parent_grade or "", grade,
                                         count, total, f"{probability:.8f}"))
        with (HERE / "course_network_edges.csv").open("w", newline="") as stream:
            writer = csv.writer(stream)
            writer.writerow(("grade_parent", "course", "mutual_information_bits"))
            for parent, course, weight in self.edges:
                writer.writerow((parent, course, f"{weight:.6f}"))


class QualificationClassifier:
    def __init__(self, rows, dependent=False):
        self.rows = rows
        self.dependent = dependent
        self.parents, self.edges = (learn_tree(rows, conditional=True) if dependent
                                    else (dict.fromkeys(COURSES), []))
        self.class_counts = Counter(row["QP"] for row in rows)
        # A key is (class, grade of the extra parent), or (class, None).
        self.counts = {course: defaultdict(Counter) for course in COURSES}
        self.totals = {course: Counter() for course in COURSES}
        for row in rows:
            for course in COURSES:
                parent = self.parents[course]
                key = (row["QP"], row[parent] if parent else None)
                self.counts[course][key][row[course]] += 1
                self.totals[course][key] += 1

    def predict_proba(self, grades):
        log_scores = {}
        for label in CLASSES:
            prior = (self.class_counts[label] + ALPHA) / (len(self.rows) + ALPHA * len(CLASSES))
            score = math.log(prior)
            for course in COURSES:
                parent = self.parents[course]
                key = (label, grades[parent] if parent else None)
                numerator = self.counts[course][key][grades[course]] + ALPHA
                denominator = self.totals[course][key] + ALPHA * len(GRADES)
                score += math.log(numerator / denominator)
            log_scores[label] = score
        # Subtracting the maximum prevents numerical underflow.
        maximum = max(log_scores.values())
        weights = {label: math.exp(log_scores[label] - maximum) for label in CLASSES}
        normalizer = sum(weights.values())
        return {label: weights[label] / normalizer for label in CLASSES}

    def predict(self, grades):
        probabilities = self.predict_proba(grades)
        label = max(CLASSES, key=lambda candidate: probabilities[candidate])
        return label, probabilities[label]


def stratified_split(rows, seed):
    """70% train / 30% test in each class, using a repeatable random seed."""
    rng = random.Random(seed)
    train, test = [], []
    for label in CLASSES:
        part = [row for row in rows if row["QP"] == label]
        rng.shuffle(part)
        cutoff = round(0.7 * len(part))
        train.extend(part[:cutoff])
        test.extend(part[cutoff:])
    rng.shuffle(train)
    rng.shuffle(test)
    assert len(train) + len(test) == len(rows)
    return train, test


def accuracy(model, test):
    correct = sum(model.predict(row)[0] == row["QP"] for row in test)
    return correct / len(test)


def run_experiments(rows):
    results = []
    example = None
    first_dependent_edges = None
    for run in range(1, 21):
        train, test = stratified_split(rows, seed=1000 + run)
        naive = QualificationClassifier(train)
        dependent = QualificationClassifier(train, dependent=True)
        majority = Counter(row["QP"] for row in train).most_common(1)[0][0]
        results.append({
            "run": run, "train_size": len(train), "test_size": len(test),
            "naive_accuracy": accuracy(naive, test),
            "dependent_accuracy": accuracy(dependent, test),
            "majority_accuracy": sum(row["QP"] == majority for row in test) / len(test),
        })
        if run == 1:
            student = test[0]
            example = (student, naive.predict_proba(student), dependent.predict_proba(student))
            first_dependent_edges = dependent.edges
    with (HERE / "classification_runs.csv").open("w", newline="") as stream:
        writer = csv.DictWriter(stream, fieldnames=list(results[0]))
        writer.writeheader()
        for result in results:
            writer.writerow({key: f"{value:.6f}" if isinstance(value, float) else value
                             for key, value in result.items()})
    return results, example, first_dependent_edges


def main():
    rows = read_data()
    print(f"Students: {len(rows)}; qualification labels: {dict(Counter(row['QP'] for row in rows))}")

    network = CourseNetwork(rows)
    network.export_cpts()
    evidence = {"EC100": "DD", "IT101": "CC", "MA101": "CD"}
    distribution = network.query("PH100", evidence)
    best_grade = max(GRADES, key=lambda grade: distribution[grade])
    assert math.isclose(sum(distribution.values()), 1.0, abs_tol=1e-10)

    results, example, first_dependent_edges = run_experiments(rows)
    summary = {}
    for name in ("naive_accuracy", "dependent_accuracy", "majority_accuracy"):
        values = [result[name] for result in results]
        summary[name] = (mean(values), stdev(values))

    lines = [
        "# CS367 Lab 04 Results", "",
        "These results use synthetic data.", "",
        "## Course-grade Bayesian network", "",
        "The network is a maximum-mutual-information tree over the eight course grades. "
        "Each course has zero or one grade parent. The CPTs use Laplace smoothing (alpha = 1).", "",
        "Learned edges (grade parent -> course):", "",
        *[f"- {parent} -> {course} (mutual information {weight:.4f} bits)"
          for parent, course, weight in network.edges], "",
        "Query: P(PH100 | EC100=DD, IT101=CC, MA101=CD)", "",
        "| PH100 grade | Probability |", "|---|---:|",
        *[f"| {grade} | {distribution[grade]:.4f} |" for grade in GRADES], "",
        f"Most probable grade: **{best_grade}**, probability **{distribution[best_grade]:.4f}**.", "",
        "This is a model estimate, not a guaranteed grade. The model sums over all unobserved courses. "
        "The effect of the observed grades depends on the learned tree.", "",
        "## Internship qualification classification", "",
        "Both classifiers used the same 20 stratified 70/30 train/test splits. "
        "For every split, the dependent model relearned its grade-dependency tree from training data only. "
        "The baseline predicts the training majority class for every test student.", "",
        "| Method | Mean accuracy | Sample SD |", "|---|---:|---:|",
        *[f"| {label} | {summary[key][0]:.4f} | {summary[key][1]:.4f} |"
          for label, key in (("Naive Bayes", "naive_accuracy"),
                             ("Dependent grades (TAN)", "dependent_accuracy"),
                             ("Majority baseline", "majority_accuracy"))], "",
        "Accuracy is correct predictions / test students. The detailed 20 runs are:", "",
        "| Run | Naive Bayes | Dependent grades | Baseline |", "|---:|---:|---:|---:|",
        *[f"| {result['run']} | {result['naive_accuracy']:.4f} | "
          f"{result['dependent_accuracy']:.4f} | {result['majority_accuracy']:.4f} |"
          for result in results], "",
        "In run 1, the dependent model added these grade-to-grade edges (QP is also a parent of every grade):", "",
        *[f"- {parent} -> {course}" for parent, course, _ in first_dependent_edges], "",
        "### Example probability output", "",
    ]
    student, naive_prob, dependent_prob = example
    lines.extend([
        "For one student held out in run 1:", "",
        ", ".join(f"{course}={student[course]}" for course in COURSES), "",
        f"Actual QP: **{student['QP']}**. Naive Bayes: P(y)={naive_prob['y']:.4f}, "
        f"P(n)={naive_prob['n']:.4f}. Dependent grades: P(y)={dependent_prob['y']:.4f}, "
        f"P(n)={dependent_prob['n']:.4f}.", "",
    ])
    (HERE / "results.md").write_text("\n".join(lines))

    print("Course edges:", ", ".join(f"{a}->{b}" for a, b, _ in network.edges))
    print("PH100 distribution:", ", ".join(f"{g}={distribution[g]:.4f}" for g in GRADES))
    print(f"Most likely PH100 grade: {best_grade} ({distribution[best_grade]:.4f})")
    for name, (avg, spread) in summary.items():
        print(f"{name}: {avg:.4f} +/- {spread:.4f}")
    print("Wrote course_cpts.csv, course_network_edges.csv, classification_runs.csv, results.md")


if __name__ == "__main__":
    main()
