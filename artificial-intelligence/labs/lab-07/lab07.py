"""Lab 7: readable decision tree and random forest, built from scratch."""
from pathlib import Path
import csv
import json
import platform
import numpy as np
import sklearn
from sklearn.tree import DecisionTreeClassifier
from sklearn.ensemble import RandomForestClassifier

ROOT = Path(__file__).resolve().parent
SEED = 3677
DEPTH = 5
TREES = 25


# STEP 1: Load 13 input columns and the final class column (0, 1 or 2).
def load_data():
    path = ROOT / "data/wine.csv"
    names = path.read_text().splitlines()[0].split(",")[:-1]
    data = np.loadtxt(path, delimiter=",", skiprows=1)
    return data[:, :-1], data[:, -1].astype(int), names


# STEP 2: Shuffle within each class, keeping every class in both sets.
def split_data(y):
    rng = np.random.default_rng(SEED)
    train, test = [], []
    for label in np.unique(y):
        rows = rng.permutation(np.flatnonzero(y == label))
        cut = int(0.8 * len(rows))
        train.extend(rows[:cut])
        test.extend(rows[cut:])
    return rng.permutation(train), rng.permutation(test)


def majority(y):
    # argmax chooses the smallest label if two counts tie.
    return int(np.argmax(np.bincount(y)))


def gini(y):
    probabilities = np.bincount(y) / len(y)
    return float(1 - np.sum(probabilities ** 2))


# STEP 3: Build a tree using only NumPy array operations.
class DecisionTree:
    def __init__(self, max_depth=DEPTH, max_features=None, seed=SEED):
        self.max_depth = max_depth
        self.max_features = max_features
        self.rng = np.random.default_rng(seed)

    def fit(self, X, y):
        self.root = self.build(X, y, depth=0)
        return self

    def build(self, X, y, depth):
        leaf = {"label": majority(y)}
        if depth >= self.max_depth or len(np.unique(y)) == 1:
            return leaf

        features = np.arange(X.shape[1])
        if self.max_features is not None:
            features = self.rng.choice(features, self.max_features,
                                       replace=False)
        best_score = gini(y)
        best_split = None
        for feature in features:
            values = np.unique(X[:, feature])
            thresholds = (values[:-1] + values[1:]) / 2
            for threshold in thresholds:
                left = X[:, feature] <= threshold
                right = ~left
                score = (left.sum() * gini(y[left])
                         + right.sum() * gini(y[right])) / len(y)
                if score < best_score - 1e-12:
                    best_score = score
                    best_split = (int(feature), float(threshold), left)

        if best_split is None:
            return leaf
        feature, threshold, left = best_split
        return {"feature": feature, "threshold": threshold,
                "left": self.build(X[left], y[left], depth + 1),
                "right": self.build(X[~left], y[~left], depth + 1)}

    def predict(self, X):
        predictions = []
        for row in X:
            node = self.root
            while "label" not in node:
                branch = "left" if row[node["feature"]] <= node["threshold"] else "right"
                node = node[branch]
            predictions.append(node["label"])
        return np.array(predictions)


# STEP 4: Bootstrap rows; choose sqrt(features) candidates at EACH node.
class RandomForest:
    def __init__(self, n_trees=TREES, max_depth=DEPTH, seed=SEED):
        self.n_trees = n_trees
        self.max_depth = max_depth
        self.seed = seed

    def fit(self, X, y):
        rng = np.random.default_rng(self.seed)
        self.trees = []
        for _ in range(self.n_trees):
            rows = rng.integers(0, len(y), size=len(y))
            tree = DecisionTree(self.max_depth, int(np.sqrt(X.shape[1])),
                                seed=int(rng.integers(0, 2**31)))
            tree.fit(X[rows], y[rows])
            self.trees.append(tree)
        return self

    def predict(self, X):
        votes = np.array([tree.predict(X) for tree in self.trees])
        return np.array([majority(column) for column in votes.T])


# STEP 5: Calculate metrics ourselves. Rows = actual, columns = predicted.
def evaluate(actual, predicted, n_classes=3):
    matrix = np.zeros((n_classes, n_classes), dtype=int)
    for truth, guess in zip(actual, predicted):
        matrix[truth, guess] += 1
    f1_scores = []
    for label in range(n_classes):
        tp = matrix[label, label]
        denominator = matrix[label, :].sum() + matrix[:, label].sum()
        f1_scores.append(2 * tp / denominator if denominator else 0.0)
    return float(np.mean(actual == predicted)), float(np.mean(f1_scores)), matrix


def main():
    X, y, names = load_data()
    train, test = split_data(y)
    out = ROOT / "results"
    out.mkdir(exist_ok=True)
    input_lines = ["LAB 7 - INPUT", "Dataset: UCI Wine (local data/wine.csv)",
                   f"Samples: {len(y)} | Features: {len(names)} | Classes: 3",
                   f"Class counts [0, 1, 2]: {np.bincount(y).tolist()}",
                   f"Train: {len(train)} | Test: {len(test)} | Seed: {SEED}",
                   f"Train classes: {np.bincount(y[train]).tolist()}",
                   f"Test classes: {np.bincount(y[test]).tolist()}",
                   f"Gini | Maximum depth: {DEPTH} | Forest trees: {TREES}",
                   "Forest: bootstrap rows, 3 candidate features per node",
                   "", "First dataset row (preview, not the test split):"]
    input_lines.extend(f"  {name}: {value:g}" for name, value in zip(names, X[0]))
    input_lines.append(f"  Actual class: {y[0]}")
    (out / "input.txt").write_text("\n".join(input_lines) + "\n")

    # STEP 6: The library classifiers are used ONLY for the comparison.
    models = {
        "Tree (scratch)": DecisionTree(),
        "Tree (sklearn)": DecisionTreeClassifier(
            criterion="gini", max_depth=DEPTH, random_state=SEED),
        "Forest (scratch)": RandomForest(),
        "Forest (sklearn)": RandomForestClassifier(
            n_estimators=TREES, criterion="gini", max_depth=DEPTH,
            max_features="sqrt", bootstrap=True, random_state=SEED,
            n_jobs=1),
    }
    summary, predictions = [], []
    lines = ["LAB 7 - OUTPUT", "Same held-out test rows for all four models.",
             "", f"{'Model':<20} {'Correct':>8} {'Accuracy':>10} {'Macro F1':>10}"]
    for name, model in models.items():
        model.fit(X[train], y[train])
        predicted = model.predict(X[test])
        accuracy, f1, matrix = evaluate(y[test], predicted)
        correct = int(np.sum(y[test] == predicted))
        lines.append(f"{name:<20} {correct:>5}/{len(test):<2} {accuracy:>9.2%} {f1:>10.4f}")
        summary.append({"model": name, "correct": correct, "test_size": len(test),
                        "accuracy": accuracy, "macro_f1": f1,
                        "confusion_matrix": matrix.tolist()})
        predictions.append(predicted)
    lines.extend(["", "Confusion matrices: rows = actual, columns = predicted",
                  "Class order: 0, 1, 2"])
    for row in summary:
        lines.append(f"\n{row['model']}")
        lines.extend("  " + " ".join(f"{v:3}" for v in r)
                     for r in row["confusion_matrix"])
    lines.extend(["", "First five test predictions:",
                  "Row index | Actual | Scratch DT | sklearn DT | Scratch RF | sklearn RF"])
    for i in range(5):
        values = [test[i], y[test[i]]] + [p[i] for p in predictions]
        lines.append(" | ".join(str(v) for v in values))
    text = "\n".join(lines) + "\n"
    (out / "output.txt").write_text(text)
    metadata = {"seed": SEED, "max_depth": DEPTH, "n_trees": TREES,
                "python": platform.python_version(), "numpy": np.__version__,
                "sklearn": sklearn.__version__, "models": summary}
    (out / "metrics.json").write_text(json.dumps(metadata, indent=2) + "\n")
    table = [r"\begin{tabular}{lrrr}\toprule",
             r"Model & Correct & Accuracy & Macro F1\\\midrule"]
    for row in summary:
        table.append(f"{row['model']} & {row['correct']}/{len(test)} & "
                     f"{100 * row['accuracy']:.2f}\\% & {row['macro_f1']:.4f} "
                     + r"\\")
    table.append(r"\bottomrule\end{tabular}")
    (out / "table.tex").write_text("\n".join(table) + "\n")
    with (out / "predictions.csv").open("w", newline="") as file:
        writer = csv.writer(file)
        writer.writerow(["row_index", "actual"] + list(models))
        for i, row in enumerate(test):
            writer.writerow([row, y[row]] + [p[i] for p in predictions])
    (out / "split.json").write_text(json.dumps(
        {"train": train.tolist(), "test": test.tolist()}, indent=2) + "\n")
    (out / "scratch_tree.json").write_text(json.dumps(
        models["Tree (scratch)"].root, indent=2) + "\n")
    print("\n".join(input_lines))
    print("\n" + text, end="")


if __name__ == "__main__":
    main()
