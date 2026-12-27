#!/bin/bash

read -p "Enter a number: " number

if (( number % 5 == 0 && number % 11 == 0 )); then
    echo "$number is divisible by both 5 and 11."
else
    echo "$number is not divisible by both 5 and 11."
fi
