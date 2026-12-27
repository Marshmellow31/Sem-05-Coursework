"""Check algorithm behavior and independently verify the saved experiment."""
from pathlib import Path
import csv
import json
import sys
import numpy as np
from sklearn.metrics import accuracy_score, f1_score, confusion_matrix
from sklearn.datasets import load_wine

ROOT = Path(__file__).resolve().parents[1]
sys.path.insert(0, str(ROOT))
from lab07 import DecisionTree, RandomForest, gini, load_data, majority

X, y, names = load_data()
reference = load_wine()
assert X.shape == (178, 13)
assert names == reference.feature_names
assert np.array_equal(X, reference.data)
assert np.array_equal(y, reference.target)
assert np.isfinite(X).all()
assert gini(np.array([0, 0])) == 0
assert gini(np.array([0, 0, 1, 1])) == 0.5
assert majority(np.array([2, 1])) == 1

# A known separable problem must yield the exact midpoint and labels.
toy_X = np.array([[1.0], [2.0], [8.0], [9.0]])
toy_y = np.array([0, 0, 1, 1])
tree = DecisionTree(max_depth=1).fit(toy_X, toy_y)
assert tree.root["threshold"] == 5.0
assert np.array_equal(tree.predict(toy_X), toy_y)
constant = DecisionTree().fit(np.ones((4, 1)), toy_y)
assert constant.root == {"label": 0}
pure = DecisionTree().fit(toy_X, np.ones(4, dtype=int))
assert pure.root == {"label": 1}
forest = RandomForest(n_trees=7).fit(toy_X, toy_y)
assert len(forest.trees) == 7
assert np.array_equal(forest.predict(toy_X), toy_y)

split = json.loads((ROOT / "results/split.json").read_text())
train, test = split["train"], split["test"]
assert len(train) == 141 and len(test) == 37
assert not set(train) & set(test)
assert sorted(train + test) == list(range(178))
assert np.bincount(y[test]).tolist() == [12, 15, 10]
rows = list(csv.DictReader((ROOT / "results/predictions.csv").open()))
assert [int(row["row_index"]) for row in rows] == test
actual = np.array([int(row["actual"]) for row in rows])
assert np.array_equal(actual, y[test])
metrics = json.loads((ROOT / "results/metrics.json").read_text())
for result in metrics["models"]:
    predicted = np.array([int(row[result["model"]]) for row in rows])
    assert np.isclose(result["accuracy"], accuracy_score(actual, predicted))
    assert np.isclose(result["macro_f1"],
                      f1_score(actual, predicted, average="macro"))
    assert np.array_equal(result["confusion_matrix"],
                          confusion_matrix(actual, predicted, labels=[0, 1, 2]))
    assert result["correct"] == int(np.sum(actual == predicted))
print("PASS: dataset matches source, toy behavior, split isolation,")
print("      all saved scores and matrices match sklearn.metrics.")
