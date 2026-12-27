#!/bin/bash

# Simple CRC example
# Data: 100100
# Generator equation: x^3 + x^2 + 1
# Generator bits: 1101

crc_division() {
    data_to_divide=$1
    generator=$2
    result=$data_to_divide

    data_length=${#data_to_divide}
    generator_length=${#generator}

    for ((i=0; i<=data_length-generator_length; i++))
    do
        # We use the generator only when the current bit is 1.
        if [ "${result:i:1}" = "1" ]
        then
            for ((j=0; j<generator_length; j++))
            do
                result_bit=${result:i+j:1}
                generator_bit=${generator:j:1}

                # This is the XOR operation.
                if [ "$result_bit" = "$generator_bit" ]
                then
                    xor_bit=0
                else
                    xor_bit=1
                fi

                position=$((i+j))
                result="${result:0:position}${xor_bit}${result:position+1}"
            done
        fi
    done

    # The final 3 bits are the CRC remainder.
    remainder=${result: -3}
}

data="100100"
generator="1101"

# x^3 means the CRC has 3 bits, so append 3 zeroes.
padded_data="${data}000"

# Sender calculates and attaches the CRC.
crc_division "$padded_data" "$generator"
sender_remainder=$remainder
transmitted_frame="${data}${sender_remainder}"

# Receiver divides the complete frame again.
crc_division "$transmitted_frame" "$generator"
receiver_remainder=$remainder

echo "Data                 : $data"
echo "Generator equation   : x^3 + x^2 + 1"
echo "Generator bits       : $generator"
echo "Data with zeroes     : $padded_data"
echo "CRC remainder        : $sender_remainder"
echo "Transmitted frame    : $transmitted_frame"
echo "Receiver remainder   : $receiver_remainder"

if [ "$receiver_remainder" = "000" ]
then
    echo "Receiver result      : No error detected"
else
    echo "Receiver result      : Error detected"
fi
