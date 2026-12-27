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

data="10110010111000101100111011110010"
first_half=${data:0:16}
second_half=${data:16:16}

first_number=$((2#$first_half))
second_number=$((2#$second_half))

sum=$((first_number + second_number))
end_around_carry_16 "$sum"
folded_sum=$result
checksum=$((folded_sum ^ 65535))

transmitted_unit="${data}$(print_binary_16 "$checksum")"

# Receiver adds the two halves and the checksum.
receiver_sum=$((first_number + second_number + checksum))
end_around_carry_16 "$receiver_sum"
receiver_sum=$result

echo "32-bit data        : $data"
echo "First half         : $first_half"
echo "Second half        : $second_half"
echo "Internet checksum  : $(print_binary_16 "$checksum")"
echo "Transmitted unit   : $transmitted_unit"
echo "Receiver total     : $(print_binary_16 "$receiver_sum")"

if ((receiver_sum == 65535))
then
    echo "Receiver result    : No error detected"
else
    echo "Receiver result    : Error detected"
fi
