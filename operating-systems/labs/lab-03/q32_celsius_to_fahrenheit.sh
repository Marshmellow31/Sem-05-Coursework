#!/bin/bash

read -p "Enter temperature in Celsius: " celsius

fahrenheit=$(awk "BEGIN { printf \"%.2f\", ($celsius * 9 / 5) + 32 }")
echo "$celsius degrees Celsius = $fahrenheit degrees Fahrenheit"
