#!/usr/bin/env bash
a=0; b=1; printf "Fibonacci series: "
for ((i=1; i<=$1; i++)); do printf "%s " "$a"; next=$((a+b)); a=$b; b=$next; done
echo
