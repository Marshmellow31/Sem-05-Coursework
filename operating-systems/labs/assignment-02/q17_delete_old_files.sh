#!/usr/bin/env bash
dir=$1
find "$dir" -type f -mtime +7 -print -delete
echo "Old files (more than 7 days) deleted from $dir"
