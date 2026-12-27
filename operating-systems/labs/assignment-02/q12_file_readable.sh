#!/usr/bin/env bash
if [[ -f $1 && -r $1 ]]; then echo "File exists and is readable"; else echo "File does not exist or is not readable"; fi
