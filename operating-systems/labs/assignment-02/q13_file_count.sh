#!/usr/bin/env bash
read -r lines words chars _ < <(wc "$1")
echo "Lines: $lines  Words: $words  Characters: $chars"
