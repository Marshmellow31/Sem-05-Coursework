#!/bin/bash

# Function for modulo-2 division used in CRC.
crc_division() {
    dividend=$1
    divisor=$2
    work=$dividend

    dividend_length=${#dividend}
    divisor_length=${#divisor}

    for ((i=0; i<=dividend_length-divisor_length; i++))
    do
        # Divide only when the current bit is 1.
        if [ "${work:i:1}" = "1" ]
        then
            for ((j=0; j<divisor_length; j++))
            do
                data_bit=${work:i+j:1}
                generator_bit=${divisor:j:1}

                # XOR: equal bits give 0, different bits give 1.
                if [ "$data_bit" = "$generator_bit" ]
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

data="00100000100000001011001110010010"
generator="100000111"

# CRC-8 has 8 remainder bits, so append 8 zeroes.
padded_data="${data}00000000"
crc_division "$padded_data" "$generator"

transmitted_frame="${data}${remainder}"

echo "Data unit         : $data"
echo "Generator         : $generator"
echo "CRC-8 remainder   : $remainder"
echo "Transmitted frame : $transmitted_frame"
