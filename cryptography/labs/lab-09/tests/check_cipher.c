/* Verification helper, separate from the submitted beginner program. */
#include <assert.h>
#define main lab_main
#include "../spn.c"
#undef main

static uint16_t undo_substitution(uint16_t value)
{
    uint16_t result = 0;
    for (int shift = 0; shift <= 12; shift += 4)
        result |= (uint16_t)(inverse_sbox[(value >> shift) & 15] << shift);
    return result;
}

static uint16_t decrypt(uint16_t value, const uint16_t keys[5])
{
    value = undo_substitution(value ^ keys[4]) ^ keys[3];
    for (int round = 2; round >= 0; round--)
        value = undo_substitution(permute(value)) ^ keys[round];
    return value;
}

int main(void)
{
    uint16_t keys[5];
    for (int i = 0; i < 16; i++)
        inverse_sbox[sbox[i]] = i;
    make_round_keys(0x3A94D63Fu, keys);
    const uint16_t expected[5] = {0x3A94, 0xA94D, 0x94D6, 0x4D63, 0xD63F};
    for (int i = 0; i < 5; i++)
        assert(keys[i] == expected[i]);
    assert(encrypt(0x26B7, keys) == 0xBCD6);
    for (int i = 0; i < 65536; i++) {
        uint16_t x = (uint16_t)i;
        assert(undo_substitution(substitute(x)) == x);
        assert(permute(permute(x)) == x);
        assert(decrypt(encrypt(x, keys), keys) == x);
    }
    puts("PASS: key schedule and 26B7 -> BCD6 reference example");
    puts("PASS: S-box inverse, permutation inverse and encryption/decryption for all 65536 inputs");
    return 0;
}
