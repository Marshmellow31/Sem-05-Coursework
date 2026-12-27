#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using Byte = std::uint8_t;
using Block = std::array<Byte, 16>;
using SBox = std::array<Byte, 256>;

// Multiply two bytes in the number system used by AES.
Byte multiply(Byte a, Byte b) {
    Byte result = 0;
    for (int i = 0; i < 8; ++i) {
        if (b & 1) result ^= a;
        bool highBit = (a & 0x80) != 0;
        a <<= 1;
        if (highBit) a ^= 0x1b;
        b >>= 1;
    }
    return result;
}

Byte power(Byte value, int exponent) {
    Byte result = 1;
    while (exponent > 0) {
        if (exponent & 1) result = multiply(result, value);
        value = multiply(value, value);
        exponent >>= 1;
    }
    return result;
}

Byte rotateLeft(Byte value, int count) {
    return static_cast<Byte>((value << count) | (value >> (8 - count)));
}

SBox makeSBox() {
    SBox box{};
    for (int i = 0; i < 256; ++i) {
        Byte inverse = i == 0 ? 0 : power(static_cast<Byte>(i), 254);
        box[i] = inverse ^ rotateLeft(inverse, 1) ^
                 rotateLeft(inverse, 2) ^ rotateLeft(inverse, 3) ^
                 rotateLeft(inverse, 4) ^ 0x63;
    }
    return box;
}

// AES-128 needs 11 round keys: the original key plus 10 new ones.
std::array<Byte, 176> expandKey(const Block& key, const SBox& box) {
    std::array<Byte, 176> keys{};
    for (int i = 0; i < 16; ++i) keys[i] = key[i];

    Byte rcon = 1;
    for (int start = 16; start < 176; start += 4) {
        Byte word[4] = {keys[start - 4], keys[start - 3],
                        keys[start - 2], keys[start - 1]};
        if (start % 16 == 0) {
            Byte first = word[0];
            word[0] = box[word[1]] ^ rcon;
            word[1] = box[word[2]];
            word[2] = box[word[3]];
            word[3] = box[first];
            rcon = multiply(rcon, 2);
        }
        for (int i = 0; i < 4; ++i)
            keys[start + i] = keys[start - 16 + i] ^ word[i];
    }
    return keys;
}

void addRoundKey(Block& state, const std::array<Byte, 176>& keys, int round) {
    for (int i = 0; i < 16; ++i) state[i] ^= keys[16 * round + i];
}

void shiftRows(Block& state) {
    Block old = state;
    for (int row = 0; row < 4; ++row)
        for (int column = 0; column < 4; ++column)
            state[row + 4 * column] = old[row + 4 * ((column + row) % 4)];
}

void mixColumns(Block& state) {
    for (int column = 0; column < 4; ++column) {
        int i = 4 * column;
        Byte a = state[i], b = state[i + 1];
        Byte c = state[i + 2], d = state[i + 3];
        state[i]     = multiply(a, 2) ^ multiply(b, 3) ^ c ^ d;
        state[i + 1] = a ^ multiply(b, 2) ^ multiply(c, 3) ^ d;
        state[i + 2] = a ^ b ^ multiply(c, 2) ^ multiply(d, 3);
        state[i + 3] = multiply(a, 3) ^ b ^ c ^ multiply(d, 2);
    }
}

Block encryptBlock(Block state, const std::array<Byte, 176>& keys,
                   const SBox& box) {
    addRoundKey(state, keys, 0);
    for (int round = 1; round <= 10; ++round) {
        for (Byte& value : state) value = box[value];
        shiftRows(state);
        if (round != 10) mixColumns(state); // AES omits this in the last round.
        addRoundKey(state, keys, round);
    }
    return state;
}

std::vector<Byte> encryptCBC(const std::string& message, const Block& key,
                             Block previous, const SBox& box) {
    std::vector<Byte> data(message.begin(), message.end());
    Byte padding = static_cast<Byte>(16 - data.size() % 16);
    data.insert(data.end(), padding, padding); // PKCS#7 padding.

    auto keys = expandKey(key, box);
    std::vector<Byte> ciphertext;
    for (std::size_t start = 0; start < data.size(); start += 16) {
        Block block{};
        for (int i = 0; i < 16; ++i)
            block[i] = data[start + i] ^ previous[i];
        block = encryptBlock(block, keys, box);
        ciphertext.insert(ciphertext.end(), block.begin(), block.end());
        previous = block;
    }
    return ciphertext;
}

int main() {
    std::string message, keyText, ivText;
    std::cout << "AES-128 CBC Encryption\n";
    std::cout << "Enter message: ";
    std::getline(std::cin, message);
    std::cout << "Enter 16-character key: ";
    std::getline(std::cin, keyText);
    std::cout << "Enter 16-character IV: ";
    std::getline(std::cin, ivText);

    if (keyText.size() != 16 || ivText.size() != 16) {
        std::cerr << "Error: key and IV must each be exactly 16 bytes.\n";
        return 1;
    }

    Block key{}, iv{};
    for (int i = 0; i < 16; ++i) {
        key[i] = static_cast<Byte>(keyText[i]);
        iv[i] = static_cast<Byte>(ivText[i]);
    }

    auto ciphertext = encryptCBC(message, key, iv, makeSBox());
    std::cout << "Ciphertext (hex): ";
    for (Byte value : ciphertext)
        std::cout << std::hex << std::setw(2) << std::setfill('0')
                  << static_cast<int>(value);
    std::cout << '\n';
}
