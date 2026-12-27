#include <array>
#include <cstdint>
#include <iomanip>
#include <iostream>
#include <string>

using namespace std;

using Block = array<uint8_t, 8>;
using Key = array<uint8_t, 7>;

// Rotate the seven key bytes to the left.
Key rotateKey(const Key &key, int places) {
    Key rotated{};
    for (int i = 0; i < 7; i++) {
        rotated[i] = key[(i + places) % 7];
    }
    return rotated;
}

// Use the first four rotated bytes as one 32-bit round key.
uint32_t makeRoundKey(const Key &key, int rotation) {
    Key rotated = rotateKey(key, rotation);
    uint32_t roundKey = 0;
    for (int i = 0; i < 4; i++) {
        roundKey = (roundKey << 8) | rotated[i];
    }
    return roundKey;
}

// F(x, k) = (x XOR k)^2, reduced to 32 bits.
uint32_t roundFunction(uint32_t x, uint32_t key) {
    uint64_t mixed = static_cast<uint64_t>(x ^ key);
    return static_cast<uint32_t>(mixed * mixed);
}

uint32_t bytesToNumber(const Block &block, int start) {
    uint32_t value = 0;
    for (int i = start; i < start + 4; i++) {
        value = (value << 8) | block[i];
    }
    return value;
}

Block numbersToBytes(uint32_t left, uint32_t right) {
    Block block{};
    for (int i = 3; i >= 0; i--) {
        block[i] = static_cast<uint8_t>(left & 0xFF);
        left >>= 8;
        block[i + 4] = static_cast<uint8_t>(right & 0xFF);
        right >>= 8;
    }
    return block;
}

// Two-round Feistel encryption.
Block encrypt(const Block &input, const Key &key) {
    uint32_t left = bytesToNumber(input, 0);
    uint32_t right = bytesToNumber(input, 4);

    for (int round = 1; round <= 2; round++) {
        uint32_t oldRight = right;
        right = left ^ roundFunction(right, makeRoundKey(key, round));
        left = oldRight;
    }
    return numbersToBytes(left, right);
}

// Reverse the Feistel rounds and use round keys in reverse order.
Block decrypt(const Block &input, const Key &key) {
    uint32_t left = bytesToNumber(input, 0);
    uint32_t right = bytesToNumber(input, 4);

    for (int round = 2; round >= 1; round--) {
        uint32_t oldLeft = left;
        left = right ^ roundFunction(left, makeRoundKey(key, round));
        right = oldLeft;
    }
    return numbersToBytes(left, right);
}

// Triple encryption: E(K0) -> D(K1) -> E(K0).
Block tripleEncrypt(const Block &plain, const Key &key0, const Key &key1) {
    return encrypt(decrypt(encrypt(plain, key0), key1), key0);
}

// Reverse of triple encryption: D(K0) -> E(K1) -> D(K0).
Block tripleDecrypt(const Block &cipher, const Key &key0, const Key &key1) {
    return decrypt(encrypt(decrypt(cipher, key0), key1), key0);
}

template <size_t N>
void readBytes(array<uint8_t, N> &data, const string &label) {
    cout << label << " (" << N << " values from 0 to 255):\n";
    for (size_t i = 0; i < N; i++) {
        int value;
        cin >> value;
        while (value < 0 || value > 255) {
            cout << "Value must be from 0 to 255. Enter again: ";
            cin >> value;
        }
        data[i] = static_cast<uint8_t>(value);
    }
}

void printBytes(const string &label, const Block &block) {
    cout << left << setw(22) << label << ": ";
    for (uint8_t byte : block) {
        cout << setw(3) << right << static_cast<int>(byte) << ' ';
    }

    cout << "  [hex: ";
    for (uint8_t byte : block) {
        cout << hex << uppercase << setw(2) << setfill('0')
             << static_cast<int>(byte);
    }
    cout << dec << setfill(' ') << "]\n";
}

int main() {
    Block plaintext{};
    Key key0{}, key1{};

    cout << "Tweaked DES: 2-round Feistel Triple Encryption\n\n";
    readBytes(plaintext, "Enter 8 plaintext bytes");
    readBytes(key0, "Enter 7 bytes for key K0");
    readBytes(key1, "Enter 7 bytes for key K1");

    Block ciphertext = tripleEncrypt(plaintext, key0, key1);
    Block recovered = tripleDecrypt(ciphertext, key0, key1);

    cout << "\nEDE sequence: Encrypt(K0) -> Decrypt(K1) -> Encrypt(K0)\n";
    printBytes("Plaintext", plaintext);
    printBytes("Ciphertext", ciphertext);
    printBytes("Recovered plaintext", recovered);
    cout << "Verification          : "
         << (recovered == plaintext ? "SUCCESS" : "FAILED") << '\n';
    return 0;
}
