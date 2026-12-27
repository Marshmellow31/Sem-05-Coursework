# Bayesian networks and Naive Bayes

Run `python3 lab04.py` to estimate a grade distribution and compare Naive Bayes with tree-augmented Naive Bayes over 20 train/test splits.

The 240 rows in `sample_grades.csv` are synthetic. Each row has eight simulated grades and a label, `QP`, determined by a threshold on the sum of the grade indices. The indices run from 0 for AA to 7 for F. A total below 32 gives `y`, otherwise `n`.

Read `results.md` for the fitted network, probabilities and classifier scores. The scores describe this example dataset.
