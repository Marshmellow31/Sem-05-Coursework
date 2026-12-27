#!/usr/bin/env bash
n=1
while IFS= read -r line || [[ -n $line ]]; do printf "%d: %s\n" "$n" "$line"; ((n++)); done < "$1"
