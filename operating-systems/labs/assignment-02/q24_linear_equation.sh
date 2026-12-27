#!/usr/bin/env bash
a=$1; b=$2
if ((a==0 && b==0)); then
  echo "Infinitely many solutions"
elif ((a==0)); then
  echo "No solution"
else
  awk -v a="$a" -v b="$b" 'BEGIN { x=-b/a; if (x == int(x)) printf "x = %d\n", x; else printf "x = %.2f\n", x }'
fi
