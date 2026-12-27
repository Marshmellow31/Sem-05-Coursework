#!/usr/bin/env bash
key=$1; shift; pos=1
for value in "$@"; do [[ $value == "$key" ]] && { echo "$key found at position $pos"; exit 0; }; ((pos++)); done
echo "$key not found"
