#!/bin/bash

echo "Enter 5 subject marks:"
read m1 m2 m3 m4 m5

avg=$(((m1+m2+m3+m4+m5)/5))

echo "Average = $avg"

if [ $avg -ge 90 ]; then
    echo "Grade: A"
elif [ $avg -ge 80 ]; then
    echo "Grade: B"
elif [ $avg -ge 70 ]; then
    echo "Grade: C"
elif [ $avg -ge 60 ]; then
    echo "Grade: D"
else
    echo "Grade: F"
fi
