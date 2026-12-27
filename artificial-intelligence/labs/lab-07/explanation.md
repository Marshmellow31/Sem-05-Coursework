# Lab 7 - understand it step by step

Open `lab07.py` beside this file. Read one step, then find its matching code.

## 1. What are we trying to do?

We know the chemical measurements of a wine sample. We want to predict which
of three wine classes it belongs to. This is **classification** because the
answer is a category, not a continuous number.

We must write a Decision Tree and a Random Forest ourselves, then compare their
predictions with the same types of models from scikit-learn.

## 2. Understand the input first

Open `data/wine.csv`. Each row is one sample. There are 178 samples.
The first 13 columns are input features: alcohol, malic acid, ash, etc.
The final column, `target`, is the known answer: 0, 1 or 2.

```text
13 measurements (X) --> model --> predicted class
                                    |
                           compare with actual y
```

In `load_data()`, `data[:, :-1]` means all rows except the final column.
`data[:, -1]` means the final column. Thus `X` has shape `(178, 13)` and
`y` has shape `(178,)`. We never pass the target as an input feature.

The CSV comes from the scikit-learn copy of the UCI Wine dataset. Original
UCI classes 1, 2, 3 become 0, 1, 2. Full references are in `data/README.md`.
This predicts cultivar class, not wine quality. No values are missing and
these tree models do not need feature scaling.

## 3. Separate learning from checking

If we checked a model only on rows it already saw, it might simply memorize
them. So `split_data()` shuffles each class and puts roughly 80% into training.
The remaining rows are held out for testing.

For each class, the training count is rounded down. We get:

| Class | Total | Train | Test |
|---|---:|---:|---:|
| 0 | 59 | 47 | 12 |
| 1 | 71 | 56 | 15 |
| 2 | 48 | 38 | 10 |
| **Total** | **178** | **141** | **37** |

This is a **stratified split**: each class appears in both sets in roughly
its original proportion. All four models receive the same rows.
The seed `3677` makes this shuffling repeatable. The exact indices are saved
in `results/split.json`. The test set does not choose our settings.

## 4. A Decision Tree asks questions

A tree repeatedly asks a question about one feature:

```text
             Is proline <= 755?
               /               \
             yes                no
        another question   another question
               ...             ...
          predict class    predict class
```

The first question above is the actual root learned in this run. The first
CSV row has proline 1065, so it takes the right branch and continues through
more questions. You can see the complete tree in `results/scratch_tree.json`;
its feature numbers are zero-based positions in the CSV (proline is feature 12).

The challenge is choosing questions that separate the classes well.

## 5. Gini tells us how mixed a group is

For class proportions `p0`, `p1`, `p2`:

```text
Gini = 1 - (p0*p0 + p1*p1 + p2*p2)
```

If every sample has the same class, Gini is zero. A group containing equal
numbers from two classes has Gini 0.5. Lower means less mixed.

Small example: labels `[0, 0, 1, 1]` have Gini 0.5. A question that separates
them into `[0, 0]` and `[1, 1]` produces two groups with Gini zero. That is a
good split. A split into `[0, 1]` and `[0, 1]` makes no improvement.

For unequal groups we use their sizes:

```text
split score = (left size * left Gini + right size * right Gini) / total size
```

`gini()` calculates impurity. `DecisionTree.build()` searches for the split
with the lowest weighted score, and accepts only a strict improvement.

## 6. How does our code find a threshold?

For each candidate feature, find its sorted unique values. Try the midpoint
between every neighboring pair. Values `[10, 12, 16]` give thresholds 11 and
14. These thresholds always produce two nonempty groups.

For each threshold:

1. Put values `<= threshold` on the left and the others on the right.
2. Calculate the weighted Gini score.
3. Keep the best feature and threshold.
4. Repeat the same process separately on the two child groups.

Repeating a function on smaller parts of the problem is **recursion**.
The tree stops when a group is pure, the maximum depth of 5 is reached,
or no candidate improves Gini. The root starts at depth 0.

At a stopping point, store the most common class. This is a **leaf**.
Ties choose the smallest class number. Tied split scores keep the first
candidate encountered. These choices make the implementation easy to follow.

`predict()` follows stored questions until it reaches a leaf and returns
that leaf's label. It does not rebuild the tree for a new sample.

## 7. Turn the tree into a Random Forest

One tree can be sensitive to the training rows. A forest combines trees
trained with different random choices.

`RandomForest.fit()` builds 25 trees. For each tree:

1. Randomly draw **141 training rows with replacement**. Some appear multiple
   times and some are omitted. This is a **bootstrap sample**.
2. At **every node**, randomly choose 3 of the 13 features as candidates,
   because `floor(sqrt(13)) = 3`.
3. Search thresholds only within those candidates and grow the tree.

Different samples and features encourage different trees. The forest uses
only training rows during all of this. Its trees have maximum depth 5 too.

For a new sample, ask all 25 trees for a class and use the majority:

```text
Illustrative votes from 5 trees: [0, 1, 1, 2, 1]
Class 1 receives the most votes --> prediction = 1
```

With three classes, a tie is possible even with 25 trees; our code chooses
the smallest tied label. `np.bincount()` counts votes and `np.argmax()` finds
the first largest count. Neither function implements a tree or a forest.

## 8. What does the library comparison do?

In `main()`, the `models` dictionary creates four models: our tree, the
library tree, our forest and the library forest. Each model follows:

```python
model.fit(X[train], y[train])       # learn from training rows
predicted = model.predict(X[test]) # predict unseen rows
```

The two scratch classes never call either scikit-learn classifier. NumPy
provides array operations; we implement splitting, tree building, bootstrapping,
voting and metrics. The library models use matching Gini, depth and forest-size
settings, but need not produce identical predictions.

Why? Random-number use and tie handling differ. Also our forest votes on hard
class labels; scikit-learn averages the trees' class probabilities before
choosing a class. This matters for leaves that contain mixed labels. The shared
seed makes each implementation repeatable; it does not force their random
samples or trees to match.

## 9. Read the scores

Open `results/output.txt` for the actual scores from this run.

| Model | Correct | Accuracy | Macro F1 |
|---|---:|---:|---:|
| Our Decision Tree | 33/37 | 89.19% | 0.8949 |
| scikit-learn Decision Tree | 33/37 | 89.19% | 0.8949 |
| Our Random Forest | 36/37 | 97.30% | 0.9726 |
| scikit-learn Random Forest | 35/37 | 94.59% | 0.9474 |

Here the trees make the same predictions. Our forest makes one fewer error
than the library forest. Random samples, feature choices and aggregation
can all affect the outcome; this does not prove our forest is generally better.

**Accuracy** = correct predictions / 37 test samples. One sample changes
accuracy by about 2.70 percentage points, so small differences need caution.

A **confusion matrix** has actual classes as rows and predicted classes as
columns. The diagonal counts correct predictions. For example, row 0 column 2
counts actual class 0 samples incorrectly predicted as class 2.

**Macro F1** gives each class equal importance. For each class:

```text
TP = correctly predicted members of that class
FP = other classes incorrectly predicted as this class
FN = members of this class predicted as another class
F1 = 2*TP / (2*TP + FP + FN)
Macro F1 = average of the three class F1 scores
```

Our `evaluate()` uses the equivalent denominator `actual class count +
predicted class count`. If both counts are zero, that class gets F1 zero.

The table describes **one fixed holdout experiment**. It does not establish
that one method is always better. We do not change settings just to improve
the test score.

## 10. Follow the complete run

```text
data/wine.csv
  --> load_data()
  --> split_data(): 141 training / 37 test
  --> fit all four models on training rows
  --> predict the same 37 unseen rows
  --> evaluate(): accuracy, macro F1, confusion matrix
  --> results/: text, metrics, predictions, split and actual scratch tree
```

## 11. Suggested reading order

Read `load_data()` and `split_data()` first, then `majority()` and `gini()`.
Next understand `DecisionTree.build()` and `predict()`. Only then read
`RandomForest`. Finally read `evaluate()` and `main()`.

Try explaining these aloud:

- Why is the target excluded from X?
- Why do we evaluate on held-out rows?
- Why does Gini zero mean a pure group?
- What changes between the trees in a forest?
- Why can two correct implementations have different results?

For setup and run commands, see `README.md`.

Library behavior reference: [RandomForestClassifier documentation](https://scikit-learn.org/stable/modules/generated/sklearn.ensemble.RandomForestClassifier.html).
