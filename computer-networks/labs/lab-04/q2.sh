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

data="11101010110000100011110110100001"
generator="10001000000100001"

# Sender calculates the 16-bit CRC.
padded_data="${data}0000000000000000"
crc_division "$padded_data" "$generator"
sender_remainder=$remainder
transmitted_frame="${data}${sender_remainder}"

# Change bit position 5, counting from the left and starting at 1.
error_position=5
index=$((error_position-1))
old_bit=${transmitted_frame:index:1}

if [ "$old_bit" = "0" ]
then
    new_bit=1
else
    new_bit=0
fi

received_frame="${transmitted_frame:0:index}${new_bit}${transmitted_frame:index+1}"

# Receiver divides the complete received frame again.
crc_division "$received_frame" "$generator"
receiver_remainder=$remainder

echo "Data unit          : $data"
echo "CRC-16 remainder   : $sender_remainder"
echo "Transmitted frame  : $transmitted_frame"
echo "Received with error: $received_frame"
echo "Receiver remainder : $receiver_remainder"

if [[ "$receiver_remainder" =~ ^0+$ ]]
then
    echo "Receiver result    : No error detected"
else
    echo "Receiver result    : Error detected"
fi
