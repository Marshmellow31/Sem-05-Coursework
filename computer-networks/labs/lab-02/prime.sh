#!/bin/bash

start=$1
end=$2

for ((num=start; num<=end; num++))
do
    if [ $num -lt 2 ]
    then
        continue
    fi

    prime=1

    for ((i=2; i<num; i++))
    do
        if [ $((num % i)) -eq 0 ]
        then
            prime=0
            break
        fi
    done

    if [ $prime -eq 1 ]
    then
        echo $num
    fi
done
