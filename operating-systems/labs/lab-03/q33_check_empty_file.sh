#!/bin/bash

read -p "Enter the file name: " file

if [[ ! -f "$file" ]]; then
    echo "File does not exist."
elif [[ ! -s "$file" ]]; then
    echo "$file is empty."
else
    echo "$file is not empty."
fi
