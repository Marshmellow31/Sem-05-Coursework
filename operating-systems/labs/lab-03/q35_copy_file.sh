#!/bin/bash

read -p "Enter source file name: " source_file
read -p "Enter destination file name: " destination_file

if [[ ! -f "$source_file" ]]; then
    echo "Source file does not exist."
else
    cp "$source_file" "$destination_file"
    echo "Contents copied successfully to $destination_file."
fi
