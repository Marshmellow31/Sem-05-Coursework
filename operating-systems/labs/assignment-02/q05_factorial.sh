#!/usr/bin/env bash
n=$1; fact=1
for ((i=2; i<=n; i++)); do fact=$((fact * i)); done
echo "Factorial of $n = $fact"
