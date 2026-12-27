#!/usr/bin/env bash
case $2 in +) r=$(($1+$3));; -) r=$(($1-$3));; '*') r=$(($1*$3));; /) r=$(($1/$3));; *) echo "Invalid operator"; exit 1;; esac
echo "Result = $r"
