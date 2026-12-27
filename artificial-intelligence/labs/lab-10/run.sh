#!/usr/bin/env bash
# Run every Lab 10 program and save its exact terminal output in results/.
set -euo pipefail
cd -- "$(dirname -- "$0")"
mkdir -p results
PY="${PYTHON:-python3}"
for prog in value_iteration gbike; do
    echo "\$ python3 $prog.py" | tee "results/${prog}_output.txt"
    "$PY" "$prog.py" | tee -a "results/${prog}_output.txt"
    echo
done
