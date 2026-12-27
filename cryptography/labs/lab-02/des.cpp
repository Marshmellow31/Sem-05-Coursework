#include <bitset>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// DES works with groups of 64 bits. A string of '0' and '1' makes
// each step easier to see and understand.
using Bits = string;

// These are the fixed DES tables. The Security Engineer supplies them.
const int INITIAL_PERMUTATION[64] = {
    58,50,42,34,26,18,10,2, 60,52,44,36,28,20,12,4,
    62,54,46,38,30,22,14,6, 64,56,48,40,32,24,16,8,
    57,49,41,33,25,17,9,1, 59,51,43,35,27,19,11,3,
    61,53,45,37,29,21,13,5, 63,55,47,39,31,23,15,7
};

const int FINAL_PERMUTATION[64] = {
    40,8,48,16,56,24,64,32, 39,7,47,15,55,23,63,31,
    38,6,46,14,54,22,62,30, 37,5,45,13,53,21,61,29,
    36,4,44,12,52,20,60,28, 35,3,43,11,51,19,59,27,
    34,2,42,10,50,18,58,26, 33,1,41,9,49,17,57,25
};

const int EXPANSION_BOX[48] = {
    32,1,2,3,4,5, 4,5,6,7,8,9, 8,9,10,11,12,13,
    12,13,14,15,16,17, 16,17,18,19,20,21,
    20,21,22,23,24,25, 24,25,26,27,28,29,
    28,29,30,31,32,1
};

const int P_BOX[32] = {
    16,7,20,21, 29,12,28,17, 1,15,23,26, 5,18,31,10,
    2,8,24,14, 32,27,3,9, 19,13,30,6, 22,11,4,25
};

const int KEY_PERMUTATION_1[56] = {
    57,49,41,33,25,17,9, 1,58,50,42,34,26,18,
    10,2,59,51,43,35,27, 19,11,3,60,52,44,36,
    63,55,47,39,31,23,15, 7,62,54,46,38,30,22,
    14,6,61,53,45,37,29, 21,13,5,28,20,12,4
};

const int KEY_PERMUTATION_2[48] = {
    14,17,11,24,1,5, 3,28,15,6,21,10,
    23,19,12,4,26,8, 16,7,27,20,13,2,
    41,52,31,37,47,55, 30,40,51,45,33,48,
    44,49,39,56,34,53, 46,42,50,36,29,32
};

const int LEFT_SHIFTS[16] = {1,1,2,2,2,2,2,2,1,2,2,2,2,2,2,1};

const int S_BOX[8][4][16] = {
  {{14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7},
   {0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8},
   {4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0},
   {15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13}},
  {{15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10},
   {3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5},
   {0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15},
   {13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9}},
  {{10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8},
   {13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1},
   {13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7},
   {1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12}},
  {{7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15},
   {13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9},
   {10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4},
   {3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14}},
  {{2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9},
   {14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6},
   {4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14},
   {11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3}},
  {{12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11},
   {10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8},
   {9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6},
   {4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13}},
  {{4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1},
   {13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6},
   {1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2},
   {6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12}},
  {{13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7},
   {1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2},
   {7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8},
   {2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11}}
};

Bits hexToBits(const string& hexText) {
    Bits result;
    for (char digit : hexText) {
        int value;
        if (digit >= '0' && digit <= '9') value = digit - '0';
        else if (digit >= 'A' && digit <= 'F') value = digit - 'A' + 10;
        else value = digit - 'a' + 10;
        result += bitset<4>(value).to_string();
    }
    return result;
}

string bitsToHex(const Bits& bits) {
    const char HEX_DIGITS[] = "0123456789ABCDEF";
    string result;
    for (size_t i = 0; i < bits.size(); i += 4) {
        result += HEX_DIGITS[stoi(bits.substr(i, 4), nullptr, 2)];
    }
    return result;
}

// Move bits into the order written in a DES table.
Bits permute(const Bits& input, const int table[], int size) {
    Bits result;
    for (int i = 0; i < size; i++) result += input[table[i] - 1];
    return result;
}

Bits xorBits(const Bits& first, const Bits& second) {
    Bits result;
    for (size_t i = 0; i < first.size(); i++)
        result += (first[i] == second[i]) ? '0' : '1';
    return result;
}

Bits rotateLeft(Bits bits, int places) {
    return bits.substr(places) + bits.substr(0, places);
}

// Make the 16 smaller keys used in the 16 DES rounds.
vector<Bits> makeRoundKeys(const Bits& key) {
    Bits reducedKey = permute(key, KEY_PERMUTATION_1, 56);
    Bits left = reducedKey.substr(0, 28);
    Bits right = reducedKey.substr(28, 28);
    vector<Bits> roundKeys;

    for (int round = 0; round < 16; round++) {
        left = rotateLeft(left, LEFT_SHIFTS[round]);
        right = rotateLeft(right, LEFT_SHIFTS[round]);
        roundKeys.push_back(permute(left + right, KEY_PERMUTATION_2, 48));
    }
    return roundKeys;
}

// This is the main calculation performed on the right half in one round.
Bits roundFunction(const Bits& right, const Bits& roundKey) {
    Bits mixed = xorBits(permute(right, EXPANSION_BOX, 48), roundKey);
    Bits afterSBoxes;

    for (int box = 0; box < 8; box++) {
        Bits group = mixed.substr(box * 6, 6);
        int row = (group[0] - '0') * 2 + (group[5] - '0');
        int column = stoi(group.substr(1, 4), nullptr, 2);
        afterSBoxes += bitset<4>(S_BOX[box][row][column]).to_string();
    }
    return permute(afterSBoxes, P_BOX, 32);
}

Bits runDES(const Bits& block, const vector<Bits>& roundKeys, bool decrypt) {
    Bits changed = permute(block, INITIAL_PERMUTATION, 64);
    Bits left = changed.substr(0, 32);
    Bits right = changed.substr(32, 32);

    for (int round = 0; round < 16; round++) {
        int keyNumber = decrypt ? 15 - round : round;
        Bits newRight = xorBits(left, roundFunction(right, roundKeys[keyNumber]));
        left = right;
        right = newRight;
    }

    // The two halves are swapped before the last permutation.
    return permute(right + left, FINAL_PERMUTATION, 64);
}

int main() {
    cout << "CS 369 - DES with Three Actors\n\n";

    // Security Engineer: supplies the standard DES tables above.
    cout << "Security Engineer: Standard S-boxes and P-box are ready.\n";

    // The sender and receiver use the same key, as allowed in the question.
    string keyHex = "133457799BBCDFF1";
    vector<Bits> roundKeys = makeRoundKeys(hexToBits(keyHex));

    // Sender: encrypts one 64-bit plaintext block.
    string plainHex = "0123456789ABCDEF";
    string cipherHex = bitsToHex(runDES(hexToBits(plainHex), roundKeys, false));
    cout << "Sender plaintext       : " << plainHex << '\n';
    cout << "Shared key             : " << keyHex << '\n';
    cout << "Sender ciphertext      : " << cipherHex << '\n';

    // Receiver: decrypts and checks whether the original data returned.
    string recoveredHex = bitsToHex(runDES(hexToBits(cipherHex), roundKeys, true));
    cout << "Receiver decrypted text: " << recoveredHex << '\n';
    cout << "Verification           : "
         << (recoveredHex == plainHex ? "SUCCESS" : "FAILED") << '\n';

    // This expected answer is a well-known DES correctness test.
    cout << "Known-answer test      : "
         << (cipherHex == "85E813540F0AB405" ? "PASSED" : "FAILED") << '\n';
    return 0;
}
