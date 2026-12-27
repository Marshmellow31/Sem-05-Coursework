#!/bin/bash

# Adds any carry back into the lower 8 bits.
end_around_carry_8() {
    number=$1

    while ((number > 255))
    do
        carry=$((number >> 8))
        lower_bits=$((number & 255))
        number=$((lower_bits + carry))
    done

    result=$number
}

print_binary_8() {
    number=$1
    binary=""

    for ((bit=7; bit>=0; bit--))
    do
        if ((number & (1 << bit)))
        then
            binary="${binary}1"
        else
            binary="${binary}0"
        fi
    done

    echo "$binary"
}

byte1=$((2#11001010))
byte2=$((2#11000010))
byte3=$((2#00111110))
byte4=$((2#11010000))

sender_sum=$((byte1 + byte2 + byte3 + byte4))
end_around_carry_8 "$sender_sum"
sender_sum=$result
checksum=$((sender_sum ^ 255))

# At the receiver, the second byte is corrupted.
corrupted_byte2=$((2#11100010))
receiver_sum=$((byte1 + corrupted_byte2 + byte3 + byte4 + checksum))
end_around_carry_8 "$receiver_sum"
receiver_sum=$result

echo "Original bytes     : 11001010 11000010 00111110 11010000"
echo "8-bit checksum     : $(print_binary_8 "$checksum")"
echo "Received bytes     : 11001010 11100010 00111110 11010000"
echo "Receiver total     : $(print_binary_8 "$receiver_sum")"

if ((receiver_sum == 255))
then
    echo "Receiver result    : No error detected"
else
    echo "Receiver result    : Error detected"
fi
