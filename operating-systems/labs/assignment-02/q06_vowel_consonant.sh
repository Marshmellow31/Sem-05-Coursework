#!/usr/bin/env bash
case "${1,,}" in a|e|i|o|u) echo "$1 is a vowel";; [a-z]) echo "$1 is a consonant";; *) echo "Invalid character";; esac
