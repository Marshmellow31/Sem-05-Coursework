#!/usr/bin/env bash
sum=0
for ((i=2; i<=$1; i+=2)); do sum=$((sum+i)); done
echo "Sum of even numbers from 1 to $1 = $sum"
