#include <iostream>
#include <string>
#include <iomanip>
using namespace std;

// Generate bytes using an 8-bit LFSR. The seed must be nonzero.
string generateKeyStream(size_t length, unsigned int seed) {
    string keyStream;
    unsigned int state = seed;

    for (size_t i = 0; i < length; i++) {
        unsigned char keyByte = 0;
        for (int bit = 0; bit < 8; bit++) {
            // Take the rightmost bit and append it to the key byte.
            keyByte = (keyByte << 1) | (state & 1);
            // XOR taps at bit positions 0, 2, 3 and 4 (LSB is 0).
            unsigned int feedback = ((state >> 0) ^ (state >> 2)
                                    ^ (state >> 3) ^ (state >> 4)) & 1;
            state = (state >> 1) | (feedback << 7);
        }
        keyStream += static_cast<char>(keyByte);
    }
    return keyStream;
}

string xorCipher(const string& input, const string& keyStream) {
    string output = input;
    for (size_t i = 0; i < input.length(); i++) {
        output[i] = static_cast<unsigned char>(input[i])
                  ^ static_cast<unsigned char>(keyStream[i]);
    }
    return output;
}

void printHex(const string& data) {
    for (unsigned char byte : data) {
        cout << hex << setw(2) << setfill('0')
             << static_cast<int>(byte) << " ";
    }
    cout << dec << '\n';
}

int main() {
    string message;
    unsigned int seed;
    cout << "Enter message: ";
    getline(cin, message);
    cout << "Enter LFSR seed (1-255): ";
    if (!(cin >> seed) || seed < 1 || seed > 255) {
        cerr << "Invalid seed. Enter a number from 1 to 255.\n";
        return 1;
    }

    string keyStream = generateKeyStream(message.length(), seed);
    string encrypted = xorCipher(message, keyStream);
    // Regenerate the same sequence to demonstrate receiver-side decryption.
    string decrypted = xorCipher(encrypted,
                                 generateKeyStream(encrypted.length(), seed));
    cout << "Key sequence (hex): ";
    printHex(keyStream);
    cout << "Ciphertext (hex): ";
    printHex(encrypted);
    cout << "Decrypted message: " << decrypted << '\n';
    cout << "Check: " << (decrypted == message ? "PASS" : "FAIL") << '\n';
    return decrypted == message ? 0 : 1;
}
