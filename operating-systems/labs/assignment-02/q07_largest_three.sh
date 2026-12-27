#!/usr/bin/env bash
largest=$1
for n in "$2" "$3"; do (( n > largest )) && largest=$n; done
echo "Largest number = $largest"
