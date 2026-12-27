/* Lab 09: Linear attack on an SPN cipher
   Compile: gcc -std=c11 -Wall -Wextra spn.c -o lab09
   Run: ./lab09 (no input needed)
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <time.h>

#define PAIRS 8000

const int sbox[16] = {
    14, 4, 13, 1, 2, 15, 11, 8, 3, 10, 6, 12, 5, 9, 0, 7
};
const int permutation[16] = {
    1, 5, 9, 13, 2, 6, 10, 14, 3, 7, 11, 15, 4, 8, 12, 16
};
int inverse_sbox[16];

/* Bit 1 is the leftmost bit; bit 16 is the rightmost bit. */
int get_bit(uint16_t value, int position)
{
    return (value >> (16 - position)) & 1;
}

/* A nibble is a group of 4 bits. Replace each nibble using sbox. */
uint16_t substitute(uint16_t value)
{
    uint16_t result = 0;
    for (int shift = 0; shift <= 12; shift += 4) {
        int nibble = (value >> shift) & 15;
        result |= (uint16_t)(sbox[nibble] << shift);
    }
    return result;
}

/* Rearrange the bits using the given permutation table. */
uint16_t permute(uint16_t value)
{
    uint16_t result = 0;
    for (int i = 1; i <= 16; i++) {
        if (get_bit(value, i))
            result |= (uint16_t)(1u << (16 - permutation[i - 1]));
    }
    return result;
}

/* Textbook schedule: five overlapping 16-bit parts of a 32-bit key.
   Example: 3A94D63F gives 3A94, A94D, 94D6, 4D63, D63F. */
void make_round_keys(uint32_t key, uint16_t round_key[5])
{
    for (int i = 0; i < 5; i++)
        round_key[i] = (uint16_t)((key >> (16 - 4 * i)) & 0xFFFFu);
}

uint16_t encrypt(uint16_t value, const uint16_t round_key[5])
{
    for (int round = 0; round < 4; round++) {
        value ^= round_key[round];
        value = substitute(value);
        if (round < 3)                  /* No permutation in round 4. */
            value = permute(value);
    }
    return value ^ round_key[4];
}

void print_bits(int value)
{
    for (int i = 7; i >= 0; i--)
        printf("%d", (value >> i) & 1);
}

/* Two random bytes make one 16-bit number. For lab use only. */
uint16_t random_word(void)
{
    int high = rand() % 256;
    int low = rand() % 256;
    return (uint16_t)((high << 8) | low);
}

int main(void)
{
    uint16_t plaintext[PAIRS], ciphertext[PAIRS], round_key[5];
    int count[256] = {0};
    int best = 0, best_score = -1, ties = 0;
    srand((unsigned int)time(NULL));

    /* 1. Build the inverse S-box and choose one random key. */
    for (int i = 0; i < 16; i++)
        inverse_sbox[sbox[i]] = i;
    uint32_t key = (uint32_t)random_word() << 16;
    key |= random_word();
    make_round_keys(key, round_key);

    /* 2. Encrypt 8000 random plaintexts with the SAME key. */
    for (int i = 0; i < PAIRS; i++) {
        plaintext[i] = random_word();
        ciphertext[i] = encrypt(plaintext[i], round_key);
    }

    /* 3. Guess the second and fourth nibbles of the last key. */
    printf("Guess  Bits 5..8,13..16  Count(z=0)  Score\n");
    for (int guess = 0; guess < 256; guess++) {
        int second = guess >> 4;
        int fourth = guess & 15;
        for (int i = 0; i < PAIRS; i++) {
            int y2 = (ciphertext[i] >> 8) & 15;
            int y4 = ciphertext[i] & 15;
            /* Undo the last XOR and S-box for these two nibbles. */
            int u2 = inverse_sbox[y2 ^ second];
            int u4 = inverse_sbox[y4 ^ fourth];
            /* Check x5 ^ x7 ^ x8 ^ u6 ^ u8 ^ u14 ^ u16. */
            int z = get_bit(plaintext[i], 5) ^ get_bit(plaintext[i], 7)
                  ^ get_bit(plaintext[i], 8)
                  ^ ((u2 >> 2) & 1) ^ (u2 & 1)
                  ^ ((u4 >> 2) & 1) ^ (u4 & 1);
            if (z == 0)
                count[guess]++;
        }
        /* 4. A larger distance from 4000 means a stronger pattern. */
        int score = abs(count[guess] - PAIRS / 2);
        printf(" %02X    ", guess);
        print_bits(guess);
        printf("          %4d          %4d\n", count[guess], score);
        if (score > best_score) {
            best = guess;
            best_score = score;
            ties = 1;
        } else if (score == best_score) {
            ties++;
        }
    }

    /* 5. Compare the guess with the actual bits (not used above). */
    int actual = (((round_key[4] >> 8) & 15) << 4) | (round_key[4] & 15);
    printf("\nCandidate bits: ");
    print_bits(best);
    printf("  Count: %d  Score: %d\n", count[best], best_score);
    printf("Actual bits:    ");
    print_bits(actual);
    printf("  Count: %d\n", count[actual]);
    printf("Top-score ties: %d (first guess selected)\n", ties);
    printf("Result: %s\n", best == actual ? "MATCH" : "NO MATCH");
    printf("A statistical attack may not succeed on every run.\n");
    return 0;
}
