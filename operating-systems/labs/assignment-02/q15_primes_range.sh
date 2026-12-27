#!/usr/bin/env bash
is_prime() { (( $1 < 2 )) && return 1; for ((d=2; d*d<= $1; d++)); do (( $1%d == 0 )) && return 1; done; return 0; }
printf "Prime numbers: "
for ((n=$1; n<=$2; n++)); do is_prime "$n" && printf "%s " "$n"; done
echo
