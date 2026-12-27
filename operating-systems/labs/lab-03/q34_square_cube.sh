#!/bin/bash

read -p "Enter a number: " number

square=$((number * number))
cube=$((number * number * number))

echo "Square of $number = $square"
echo "Cube of $number = $cube"
