#!/bin/bash

echo "Enter a number or string:"
read n

if ! [[ "$n" =~ ^[0-9]+$ ]]
then
    echo "$n is a string, not a Fibonacci number"
    exit
fi

a=0
b=1

while [ $a -lt $n ]
do
    temp=$((a + b))
    a=$b
    b=$temp
done

if [ $a -eq $n ]
then
    echo "$n is a Fibonacci number"
else
    echo "$n is not a Fibonacci number"
fi
