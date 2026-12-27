#!/usr/bin/env bash
a=$1; b=$2; echo "Before: a=$a, b=$b"; a=$((a+b)); b=$((a-b)); a=$((a-b)); echo "After:  a=$a, b=$b"
