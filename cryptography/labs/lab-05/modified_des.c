/*
 * Course: CS 369 - Introduction to Cryptography and Network Security Lab
 * Program: Three-round modified DES
 */

#include <stdio.h>

/* The permutation tables given in the assignment. */
const int P10[10] = {4, 5, 2, 7, 3, 10, 1, 9, 8, 6};
const int P8[8] = {6, 3, 7, 9, 8, 5, 10, 4};
const int IP[8] = {2, 6, 3, 1, 4, 8, 5, 7};
const int IP_INVERSE[8] = {4, 1, 3, 5, 7, 2, 8, 6};
const int EXPANSION[8] = {4, 1, 2, 3, 2, 3, 4, 1};
const int P4[4] = {2, 4, 3, 1};

/* S-box values written as decimal numbers instead of two-bit strings. */
const int S0[4][4] = {
    {1, 0, 3, 2},
    {3, 2, 1, 0},
    {0, 2, 1, 3},
    {3, 1, 3, 2}
};

const int S1[4][4] = {
    {0, 1, 2, 3},
    {2, 0, 1, 3},
    {3, 0, 1, 0},
    {2, 1, 0, 3}
};

/*
 * Rearrange bits according to a permutation table.
 * Position 1 means the leftmost (most significant) input bit.
 */
unsigned int permute(unsigned int input, const int table[],
                     int outputSize, int inputSize) {
    unsigned int output = 0;
    int i;

    for (i = 0; i < outputSize; i++) {
        int shift = inputSize - table[i];
        unsigned int bit = (input >> shift) & 1U;
        output = (output << 1) | bit;
    }

    return output;
}

/* Circularly shift one 5-bit half to the left by one position. */
unsigned int leftShift5(unsigned int half) {
    unsigned int firstBit = (half >> 4) & 1U;
    return ((half << 1) & 0x1FU) | firstBit;
}

/* Generate k1, k2 and k3 from the 10-bit key. */
void generateRoundKeys(unsigned int key, unsigned int roundKeys[3]) {
    unsigned int changedKey = permute(key, P10, 10, 10);
    unsigned int left = (changedKey >> 5) & 0x1FU;
    unsigned int right = changedKey & 0x1FU;
    int round;

    for (round = 0; round < 3; round++) {
        /* One more Shift gives Shift, Shift^2 and Shift^3. */
        left = leftShift5(left);
        right = leftShift5(right);

        changedKey = (left << 5) | right;
        roundKeys[round] = permute(changedKey, P8, 8, 10);
    }
}

/* Look up one 4-bit value in an S-box. */
unsigned int useSBox(unsigned int input, const int box[4][4]) {
    /* The outer bits form the row; the middle bits form the column. */
    unsigned int row = ((input & 0x8U) >> 2) | (input & 0x1U);
    unsigned int column = (input >> 1) & 0x3U;
    return (unsigned int)box[row][column];
}

/* Calculate F(R, K) = P4(S(E(R) XOR K)). */
unsigned int roundFunction(unsigned int right, unsigned int roundKey) {
    unsigned int expanded = permute(right, EXPANSION, 8, 4);
    unsigned int mixed = expanded ^ roundKey;
    unsigned int leftPart = (mixed >> 4) & 0xFU;
    unsigned int rightPart = mixed & 0xFU;
    unsigned int sBoxOutput;

    sBoxOutput = (useSBox(leftPart, S0) << 2)
                 | useSBox(rightPart, S1);

    return permute(sBoxOutput, P4, 4, 4);
}

/* Apply one round without swapping the two halves. */
unsigned int applyRound(unsigned int block, unsigned int roundKey) {
    unsigned int left = (block >> 4) & 0xFU;
    unsigned int right = block & 0xFU;

    left = left ^ roundFunction(right, roundKey);
    return (left << 4) | right;
}

/* Exchange the left and right 4-bit halves. */
unsigned int swapHalves(unsigned int block) {
    return ((block & 0xFU) << 4) | ((block >> 4) & 0xFU);
}

/* Encrypt an 8-bit plaintext using the three round keys in order. */
unsigned int encrypt(unsigned int plaintext, const unsigned int roundKeys[3]) {
    unsigned int block = permute(plaintext, IP, 8, 8);

    block = applyRound(block, roundKeys[0]);
    block = swapHalves(block);
    block = applyRound(block, roundKeys[1]);
    block = swapHalves(block);
    block = applyRound(block, roundKeys[2]);

    return permute(block, IP_INVERSE, 8, 8);
}

/* Decryption performs the same operations with the keys reversed. */
unsigned int decrypt(unsigned int ciphertext,
                     const unsigned int roundKeys[3]) {
    unsigned int block = permute(ciphertext, IP, 8, 8);

    block = applyRound(block, roundKeys[2]);
    block = swapHalves(block);
    block = applyRound(block, roundKeys[1]);
    block = swapHalves(block);
    block = applyRound(block, roundKeys[0]);

    return permute(block, IP_INVERSE, 8, 8);
}

int main(void) {
    unsigned int plaintext;
    unsigned int key;
    unsigned int roundKeys[3];
    unsigned int ciphertext;
    unsigned int decryptedText;

    printf("Enter plaintext (1 to 255): ");
    if (scanf("%u", &plaintext) != 1 || plaintext < 1 || plaintext > 255) {
        printf("Invalid plaintext. Please enter a positive 8-bit integer.\n");
        return 1;
    }

    printf("Enter key (1 to 1023): ");
    if (scanf("%u", &key) != 1 || key < 1 || key > 1023) {
        printf("Invalid key. Please enter a positive 10-bit integer.\n");
        return 1;
    }

    generateRoundKeys(key, roundKeys);
    ciphertext = encrypt(plaintext, roundKeys);
    decryptedText = decrypt(ciphertext, roundKeys);

    printf("Ciphertext: %u\n", ciphertext);
    printf("Decrypted text: %u\n", decryptedText);

    return 0;
}
