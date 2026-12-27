#!/bin/bash

end_around_carry_16() {
    number=$1

    while ((number > 65535))
    do
        carry=$((number >> 16))
        lower_bits=$((number & 65535))
        number=$((lower_bits + carry))
    done

    result=$number
}

print_binary_16() {
    number=$1
    binary=""

    for ((bit=15; bit>=0; bit--))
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

word1=$((2#1100101011000010))
word2=$((2#0011111011010000))

sum=$((word1 + word2))
end_around_carry_16 "$sum"
folded_sum=$result

# Flip all 16 bits to get the 1's complement checksum.
checksum=$((folded_sum ^ 65535))

# The receiver adds both words and the checksum.
receiver_sum=$((word1 + word2 + checksum))
end_around_carry_16 "$receiver_sum"
receiver_sum=$result

echo "Word 1             : $(print_binary_16 "$word1")"
echo "Word 2             : $(print_binary_16 "$word2")"
echo "Folded sum         : $(print_binary_16 "$folded_sum")"
echo "1's complement sum : $(print_binary_16 "$checksum")"
echo "Receiver total     : $(print_binary_16 "$receiver_sum")"

if ((receiver_sum == 65535))
then
    echo "Receiver result    : No error detected"
else
    echo "Receiver result    : Error detected"
fi
