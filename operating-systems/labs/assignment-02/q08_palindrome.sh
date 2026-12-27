#!/usr/bin/env bash
s=$1; rev=$(printf '%s' "$s" | rev)
[[ $s == "$rev" ]] && echo "$s is a palindrome" || echo "$s is not a palindrome"
