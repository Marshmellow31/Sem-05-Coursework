# Decision trees and random forests

Compare two implementations with scikit-learn on the [UCI Wine dataset](data/README.md).
The [walkthrough](explanation.md) explains how the models split the data and how to interpret the scores.

From this directory, use Python 3.12 in a virtual environment.

```bash
python3 -m pip install -r requirements.txt
python3 lab07.py
python3 tools/check_results.py
```

The program writes scores, predictions and the train/test split to `results/`.
The checker verifies the dataset, split and metrics.
