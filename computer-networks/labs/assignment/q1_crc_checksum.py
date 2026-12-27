# Computer Networks Assignment - Question 1
# CRC (CRC-8, CRC-16-CCITT, CRC-32) and 1's complement checksums


def xor_bits(a, b):
    """XOR two equal-length bit strings."""
    return "".join("0" if x == y else "1" for x, y in zip(a, b))


def crc_divide(dividend, generator, show_steps=False):
    """Modulo-2 division. Returns the remainder (len(generator) - 1 bits)."""
    work = list(dividend)
    g = len(generator)
    for i in range(len(dividend) - g + 1):
        if work[i] == "1":
            before = "".join(work[i:i + g])
            after = xor_bits(before, generator)
            work[i:i + g] = list(after)
            if show_steps:
                print(f"    step at bit {i:2d}: {before} XOR {generator} = {after}")
    return "".join(work[-(g - 1):])


def crc_sender(data, generator, show_steps=False):
    r = len(generator) - 1
    remainder = crc_divide(data + "0" * r, generator, show_steps)
    return remainder, data + remainder


def crc_receiver(frame, generator):
    remainder = crc_divide(frame, generator)
    ok = set(remainder) == {"0"}
    return remainder, ok


def ones_complement_sum(words, bits):
    """Add words with end-around carry."""
    mask = (1 << bits) - 1
    total = 0
    for w in words:
        total += w
        while total > mask:                      # wrap the carry around
            total = (total & mask) + (total >> bits)
    return total


def checksum(words, bits):
    return ones_complement_sum(words, bits) ^ ((1 << bits) - 1)


def b(n, bits):
    return format(n, f"0{bits}b")


def line(title):
    print("\n" + "=" * 70)
    print(title)
    print("=" * 70)


# ---------------------------------------------------------------- Q1(a)
line("Q1(a)  CRC-8   generator x^8 + x^2 + x + 1  ->  100000111")
data = "00100000100000001011001110010010"
gen = "100000111"
rem, frame = crc_sender(data, gen)
print("Data (32 bits)     :", data)
print("Generator          :", gen)
print("Data + 8 zeros     :", data + "0" * 8)
print("CRC remainder      :", rem)
print("Transmitted frame  :", frame, f"({len(frame)} bits)")
r, ok = crc_receiver(frame, gen)
print("Receiver remainder :", r, "->", "NO ERROR" if ok else "ERROR")

# ---------------------------------------------------------------- Q1(b)
line("Q1(b)  CRC-16-CCITT   x^16 + x^12 + x^5 + 1  ->  10001000000100001")
data = "11101010110000100011110110100001"
gen = "10001000000100001"
rem, frame = crc_sender(data, gen)
print("Data (32 bits)     :", data)
print("CRC remainder      :", rem)
print("Transmitted frame  :", frame, f"({len(frame)} bits)")
r, ok = crc_receiver(frame, gen)
print("Receiver (clean)   : remainder", r, "->", "NO ERROR" if ok else "ERROR")

pos = 5                                   # bit 5 counted from the left, starting at 1
i = pos - 1
flipped = "1" if frame[i] == "0" else "0"
bad = frame[:i] + flipped + frame[i + 1:]
print(f"\nSimulating single-bit error at bit position {pos} (from the left, 1-based)")
print("Original frame     :", frame)
print("Corrupted frame    :", bad)
print("                     " + " " * i + "^ flipped")
r, ok = crc_receiver(bad, gen)
print("Receiver remainder :", r)
print("Result             :", "NO ERROR" if ok else "ERROR DETECTED - frame discarded")

# ---------------------------------------------------------------- Q1(c)
line("Q1(c)  CRC-32   generator 0x04C11DB7  ->  100000100110000010001110110110111")
data = "11010001110010111010011110010000"
gen = "100000100110000010001110110110111"
rem, frame = crc_sender(data, gen)
print("Data (32 bits)     :", data)
print("Generator (33 bits):", gen, "= 0x1" + format(int(gen, 2) & 0xFFFFFFFF, "08X"))
print("CRC-32 remainder   :", rem, "= 0x" + format(int(rem, 2), "08X"))
print("Transmitted frame  :", frame, f"({len(frame)} bits)")
r, ok = crc_receiver(frame, gen)
print("Receiver remainder :", r)
print("Result             :", "zero remainder -> NO ERROR" if ok else "ERROR")

# ---------------------------------------------------------------- Q1(d)
line("Q1(d)  16-bit 1's complement checksum (two 16-bit words)")
w = [int("1100101011000010", 2), int("0011111011010000", 2)]
s = ones_complement_sum(w, 16)
c = checksum(w, 16)
print("Word 1             :", b(w[0], 16))
print("Word 2             :", b(w[1], 16))
print("Raw sum            :", b(w[0] + w[1], 17), "(17 bits)")
print("Sum after wrap     :", b(s, 16))
print("Checksum (1's comp):", b(c, 16), "= 0x" + format(c, "04X"))
rs = ones_complement_sum(w + [c], 16)
print("Receiver: W1+W2+C  :", b(rs, 16), "->", "ALL 1s -> ACCEPT" if rs == 0xFFFF else "ERROR")

# ---------------------------------------------------------------- Q1(e)
line("Q1(e)  8-bit checksum on four 8-bit segments + corrupted 2nd byte")
segs = ["11001010", "11000010", "00111110", "11010000"]
nums = [int(x, 2) for x in segs]
c = checksum(nums, 8)
for k, x in enumerate(segs, 1):
    print(f"Segment {k}          : {x}")
print("Sum after wrap     :", b(ones_complement_sum(nums, 8), 8))
print("Checksum           :", b(c, 8))
print("\nSender sends       :", " ".join(segs), "|", b(c, 8))
good = ones_complement_sum(nums + [c], 8)
print("Receiver (clean)   : sum =", b(good, 8), "->", "ACCEPT" if good == 0xFF else "ERROR")
recv = nums.copy()
recv[1] = int("11100010", 2)
print("\nReceived segment 2 : 11100010 (expected 11000010)")
rs = ones_complement_sum(recv + [c], 8)
print("Receiver sum       :", b(rs, 8))
print("Complement         :", b(rs ^ 0xFF, 8))
print("Result             :", "ACCEPT" if rs == 0xFF else "ERROR DETECTED - data discarded")

# ---------------------------------------------------------------- Q1(f)
line("Q1(f)  Internet checksum on a 32-bit number split into 16-bit halves")
num = "10110010111000101100111011110010"
h = [int(num[:16], 2), int(num[16:], 2)]
c = checksum(h, 16)
print("32-bit number      :", num)
print("High half          :", b(h[0], 16), "= 0x" + format(h[0], "04X"))
print("Low half           :", b(h[1], 16), "= 0x" + format(h[1], "04X"))
print("Sum after wrap     :", b(ones_complement_sum(h, 16), 16))
print("Checksum           :", b(c, 16), "= 0x" + format(c, "04X"))
print("Transmitted        :", num + b(c, 16))
rs = ones_complement_sum(h + [c], 16)
print("Receiver sum       :", b(rs, 16), "->", "ALL 1s -> ERROR-FREE" if rs == 0xFFFF else "ERROR")
