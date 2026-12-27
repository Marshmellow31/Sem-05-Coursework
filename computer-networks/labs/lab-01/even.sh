#!/bin/bash

read start
read end

for((i=start;i<end;i++))
do
  if((i%2==0))
  then
    echo "$i"
  fi
done
