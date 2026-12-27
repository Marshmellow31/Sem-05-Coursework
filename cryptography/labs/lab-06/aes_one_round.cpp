#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>

using Byte = std::uint8_t;
using Block = std::array<Byte, 16>;
using Table = std::array<Byte, 256>;

// AES multiplication works in GF(2^8), reduced by x^8 + x^4 + x^3 + x + 1.
Byte multiply(Byte a, Byte b) {
    Byte answer = 0;
    for (int bit = 0; bit < 8; ++bit) {
        if (b & 1) answer ^= a;
        bool highBit = (a & 0x80) != 0;
        a <<= 1;
        if (highBit) a ^= 0x1b;
        b >>= 1;
    }
    return answer;
}

Byte power(Byte value, int exponent) {
    Byte answer = 1;
    while (exponent > 0) {
        if (exponent & 1) answer = multiply(answer, value);
        value = multiply(value, value);
        exponent >>= 1;
    }
    return answer;
}

Byte rotateLeft(Byte value, int count) {
    return static_cast<Byte>((value << count) | (value >> (8 - count)));
}

void makeSBoxes(Table& sBox, Table& inverseSBox) {
    for (int x = 0; x < 256; ++x) {
        // 0 has inverse 0 by AES convention; for other bytes, a^254 = a^-1.
        Byte inverse = x == 0 ? 0 : power(static_cast<Byte>(x), 254);
        Byte result = inverse ^ rotateLeft(inverse, 1) ^
                      rotateLeft(inverse, 2) ^ rotateLeft(inverse, 3) ^
                      rotateLeft(inverse, 4) ^ 0x63;
        sBox[x] = result;
        inverseSBox[result] = static_cast<Byte>(x);
    }
}

void addRoundKey(Block& state, const Block& key) {
    for (int i = 0; i < 16; ++i) state[i] ^= key[i];
}

void substitute(Block& state, const Table& table) {
    for (Byte& value : state) value = table[value];
}

// AES stores each column in four consecutive bytes.
// State position (row, column) is row + 4 * column.
void shiftRows(Block& state, bool inverse = false) {
    Block old = state;
    for (int row = 0; row < 4; ++row) {
        for (int column = 0; column < 4; ++column) {
            int source = inverse ? (column + 4 - row) % 4
                                 : (column + row) % 4;
            state[row + 4 * column] = old[row + 4 * source];
        }
    }
}

void mixColumns(Block& state, bool inverse = false) {
    for (int column = 0; column < 4; ++column) {
        Byte a = state[4 * column];
        Byte b = state[4 * column + 1];
        Byte c = state[4 * column + 2];
        Byte d = state[4 * column + 3];
        if (!inverse) {
            state[4 * column]     = multiply(a, 2) ^ multiply(b, 3) ^ c ^ d;
            state[4 * column + 1] = a ^ multiply(b, 2) ^ multiply(c, 3) ^ d;
            state[4 * column + 2] = a ^ b ^ multiply(c, 2) ^ multiply(d, 3);
            state[4 * column + 3] = multiply(a, 3) ^ b ^ c ^ multiply(d, 2);
        } else {
            state[4 * column]     = multiply(a, 14) ^ multiply(b, 11) ^ multiply(c, 13) ^ multiply(d, 9);
            state[4 * column + 1] = multiply(a, 9) ^ multiply(b, 14) ^ multiply(c, 11) ^ multiply(d, 13);
            state[4 * column + 2] = multiply(a, 13) ^ multiply(b, 9) ^ multiply(c, 14) ^ multiply(d, 11);
            state[4 * column + 3] = multiply(a, 11) ^ multiply(b, 13) ^ multiply(c, 9) ^ multiply(d, 14);
        }
    }
}

// Generate only the first round key from the original 128-bit key.
Block firstRoundKey(const Block& key, const Table& sBox) {
    Block roundKey{};
    Byte word[4] = {key[13], key[14], key[15], key[12]}; // RotWord
    for (Byte& value : word) value = sBox[value];         // SubWord
    word[0] ^= 0x01;                                       // Rcon[1]
    for (int i = 0; i < 4; ++i) roundKey[i] = key[i] ^ word[i];
    for (int i = 4; i < 16; ++i) roundKey[i] = key[i] ^ roundKey[i - 4];
    return roundKey;
}

void printBlock(const char* label, const Block& block) {
    std::cout << std::left << std::setw(24) << label;
    for (Byte value : block) {
        std::cout << std::hex << std::right << std::setw(2)
                  << std::setfill('0') << static_cast<int>(value);
    }
    std::cout << std::dec << std::setfill(' ') << '\n';
}

int main() {
    // Published AES-128 example values make this one round easy to check.
    const Block plaintext = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55, 0x66, 0x77,
                             0x88, 0x99, 0xaa, 0xbb, 0xcc, 0xdd, 0xee, 0xff};
    const Block key = {0x00, 0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 0x07,
                       0x08, 0x09, 0x0a, 0x0b, 0x0c, 0x0d, 0x0e, 0x0f};

    Table sBox{}, inverseSBox{};
    makeSBoxes(sBox, inverseSBox);
    Block roundKey = firstRoundKey(key, sBox);
    Block state = plaintext;

    std::cout << "AES-128: one encryption round and its inverse\n\n";
    printBlock("Plaintext:", plaintext);
    printBlock("Original key:", key);
    printBlock("Round 1 key:", roundKey);
    std::cout << '\n';

    addRoundKey(state, key);    // Standard AES step before round 1
    printBlock("Initial AddRoundKey:", state);
    substitute(state, sBox);
    printBlock("After SubBytes:", state);
    shiftRows(state);
    printBlock("After ShiftRows:", state);
    mixColumns(state);
    printBlock("After MixColumns:", state);
    addRoundKey(state, roundKey);
    printBlock("After round 1:", state);

    // Reverse the operations in the opposite order.
    addRoundKey(state, roundKey);
    mixColumns(state, true);
    shiftRows(state, true);
    substitute(state, inverseSBox);
    addRoundKey(state, key);
    std::cout << '\n';
    printBlock("Decrypted plaintext:", state);
    std::cout << (state == plaintext ? "Check: PASS\n" : "Check: FAIL\n");
    return state == plaintext ? 0 : 1;
}
