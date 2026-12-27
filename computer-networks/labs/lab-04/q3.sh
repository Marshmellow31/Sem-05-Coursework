#!/bin/bash

crc_division() {
    dividend=$1
    divisor=$2
    work=$dividend
    dividend_length=${#dividend}
    divisor_length=${#divisor}

    for ((i=0; i<=dividend_length-divisor_length; i++))
    do
        if [ "${work:i:1}" = "1" ]
        then
            for ((j=0; j<divisor_length; j++))
            do
                if [ "${work:i+j:1}" = "${divisor:j:1}" ]
                then
                    new_bit=0
                else
                    new_bit=1
                fi

                position=$((i+j))
                work="${work:0:position}${new_bit}${work:position+1}"
            done
        fi
    done

    remainder_length=$((divisor_length-1))
    remainder=${work: -remainder_length}
}

data="11010001110010111010011110010000"
generator="100000100110000010001110110110111"

# The generator has degree 32, so append 32 zeroes.
padded_data="${data}00000000000000000000000000000000"
crc_division "$padded_data" "$generator"
sender_remainder=$remainder
transmitted_frame="${data}${sender_remainder}"

# Receiver checks the complete 64-bit frame.
crc_division "$transmitted_frame" "$generator"
receiver_remainder=$remainder

echo "Data unit          : $data"
echo "CRC-32 remainder   : $sender_remainder"
echo "Transmitted frame  : $transmitted_frame"
echo "Receiver remainder : $receiver_remainder"

if [[ "$receiver_remainder" =~ ^0+$ ]]
then
    echo "Receiver result    : Frame accepted"
else
    echo "Receiver result    : Error detected"
fi
