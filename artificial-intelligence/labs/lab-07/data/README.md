# Wine dataset

- Original source: [UCI Wine](https://archive.ics.uci.edu/dataset/109/wine).
- Citation: Aeberhard, S. & Forina, M. (1992). *Wine [Dataset]*. UCI Machine Learning Repository. https://doi.org/10.24432/C5PC7J
- Local copy: `wine.csv`, exported from scikit-learn's bundled `load_wine()` dataset.
- Loader reference: https://scikit-learn.org/stable/modules/generated/sklearn.datasets.load_wine.html
- UCI lists the dataset under CC BY 4.0: https://creativecommons.org/licenses/by/4.0/

There are **178 rows, 13 numerical input features, and 3 classes**. The wines
come from three cultivars grown in the same region in Italy. This is a teaching
classification task, not a prediction of wine quality.

Features, in CSV order:

1. alcohol
2. malic_acid
3. ash
4. alcalinity_of_ash
5. magnesium
6. total_phenols
7. flavanoids
8. nonflavanoid_phenols
9. proanthocyanins
10. color_intensity
11. hue
12. od280/od315_of_diluted_wines
13. proline

The final `target` column is the answer, **not an input feature**. The original
UCI labels 1, 2, 3 are represented as 0, 1, 2 in this scikit-learn export.
Their counts are 59, 71 and 48. No values are missing, so imputation is unnecessary.
Tree thresholds do not require feature standardization; inputs stay in their
original units.
