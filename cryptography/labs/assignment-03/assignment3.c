/* CS-369 Lab Assignment III: ECC Diffie-Hellman + Triple-AES'-512 + SHA-512 MAC
   Compile: gcc -std=c11 -Wall -Wextra assignment3.c -o assignment3
   Run: ./assignment3   (asks for nA, nB and a 16-byte hex message)
*/
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>

/* ===================== Part 1: elliptic curve over Z_1021 ===================== */
#define P 1021
#define CA_ 449            /* curve: y^2 = x^3 + 449x + 233 (mod 1021) */
#define CB_ 233

typedef struct { int x, y, inf; } Pt;   /* inf=1 -> point at infinity Theta=(0,1) */

static int md(long v) { v %= P; return (int)(v < 0 ? v + P : v); }

static int modpow(long b, long e) {      /* b^e mod P */
    long r = 1; b = md(b);
    while (e) { if (e & 1) r = r * b % P; b = b * b % P; e >>= 1; }
    return (int)r;
}
static int modinv(int a) { return modpow(a, P - 2); }   /* Fermat, P prime */

/* point addition (handles doubling, inverses and infinity) */
static Pt ec_add(Pt a, Pt b) {
    Pt r = {0, 1, 1};
    if (a.inf) return b;
    if (b.inf) return a;
    long lam;
    if (a.x == b.x) {
        if (md(a.y + b.y) == 0) return r;                     /* P + (-P) = Theta */
        lam = (3L * a.x * a.x + CA_) % P * modinv(md(2L * a.y)) % P;   /* doubling */
    } else {
        lam = md(b.y - a.y) * (long)modinv(md(b.x - a.x)) % P;
    }
    r.x = md(lam * lam - a.x - b.x);
    r.y = md(lam * (a.x - r.x) - a.y);
    r.inf = 0;
    return r;
}

/* scalar multiplication k*A by double-and-add (k up to 2^31 fits in uint64) */
static Pt ec_mul(uint64_t k, Pt a) {
    Pt r = {0, 1, 1};
    while (k) { if (k & 1) r = ec_add(r, a); a = ec_add(a, a); k >>= 1; }
    return r;
}

/* pick a random non-infinity point on the curve */
static Pt random_point(void) {
    for (;;) {
        int x = rand() % P;
        int rhs = md((long)x * x % P * x + (long)CA_ * x + CB_);
        for (int y = 0; y < P; y++)
            if ((long)y * y % P == rhs) { Pt q = {x, y, 0}; return q; }
    }
}

/* ===================== Part 2: SHA-512 ===================== */
static const uint64_t K512[80] = {
0x428a2f98d728ae22ULL,0x7137449123ef65cdULL,0xb5c0fbcfec4d3b2fULL,0xe9b5dba58189dbbcULL,0x3956c25bf348b538ULL,
0x59f111f1b605d019ULL,0x923f82a4af194f9bULL,0xab1c5ed5da6d8118ULL,0xd807aa98a3030242ULL,0x12835b0145706fbeULL,
0x243185be4ee4b28cULL,0x550c7dc3d5ffb4e2ULL,0x72be5d74f27b896fULL,0x80deb1fe3b1696b1ULL,0x9bdc06a725c71235ULL,
0xc19bf174cf692694ULL,0xe49b69c19ef14ad2ULL,0xefbe4786384f25e3ULL,0x0fc19dc68b8cd5b5ULL,0x240ca1cc77ac9c65ULL,
0x2de92c6f592b0275ULL,0x4a7484aa6ea6e483ULL,0x5cb0a9dcbd41fbd4ULL,0x76f988da831153b5ULL,0x983e5152ee66dfabULL,
0xa831c66d2db43210ULL,0xb00327c898fb213fULL,0xbf597fc7beef0ee4ULL,0xc6e00bf33da88fc2ULL,0xd5a79147930aa725ULL,
0x06ca6351e003826fULL,0x142929670a0e6e70ULL,0x27b70a8546d22ffcULL,0x2e1b21385c26c926ULL,0x4d2c6dfc5ac42aedULL,
0x53380d139d95b3dfULL,0x650a73548baf63deULL,0x766a0abb3c77b2a8ULL,0x81c2c92e47edaee6ULL,0x92722c851482353bULL,
0xa2bfe8a14cf10364ULL,0xa81a664bbc423001ULL,0xc24b8b70d0f89791ULL,0xc76c51a30654be30ULL,0xd192e819d6ef5218ULL,
0xd69906245565a910ULL,0xf40e35855771202aULL,0x106aa07032bbd1b8ULL,0x19a4c116b8d2d0c8ULL,0x1e376c085141ab53ULL,
0x2748774cdf8eeb99ULL,0x34b0bcb5e19b48a8ULL,0x391c0cb3c5c95a63ULL,0x4ed8aa4ae3418acbULL,0x5b9cca4f7763e373ULL,
0x682e6ff3d6b2b8a3ULL,0x748f82ee5defb2fcULL,0x78a5636f43172f60ULL,0x84c87814a1f0ab72ULL,0x8cc702081a6439ecULL,
0x90befffa23631e28ULL,0xa4506cebde82bde9ULL,0xbef9a3f7b2c67915ULL,0xc67178f2e372532bULL,0xca273eceea26619cULL,
0xd186b8c721c0c207ULL,0xeada7dd6cde0eb1eULL,0xf57d4f7fee6ed178ULL,0x06f067aa72176fbaULL,0x0a637dc5a2c898a6ULL,
0x113f9804bef90daeULL,0x1b710b35131c471bULL,0x28db77f523047d84ULL,0x32caab7b40c72493ULL,0x3c9ebe0a15c9bebcULL,
0x431d67c49c100d4cULL,0x4cc5d4becb3e42b6ULL,0x597f299cfc657e2aULL,0x5fcb6fab3ad6faecULL,0x6c44198c4a475817ULL};

#define ROR(x,n) (((x) >> (n)) | ((x) << (64 - (n))))

static void sha512_block(uint64_t h[8], const uint8_t *blk) {
    uint64_t w[80], a, b, c, d, e, f, g, hh;
    for (int i = 0; i < 16; i++) {            /* big-endian message words */
        w[i] = 0;
        for (int j = 0; j < 8; j++) w[i] = (w[i] << 8) | blk[i * 8 + j];
    }
    for (int i = 16; i < 80; i++) {
        uint64_t s0 = ROR(w[i-15],1) ^ ROR(w[i-15],8) ^ (w[i-15] >> 7);
        uint64_t s1 = ROR(w[i-2],19) ^ ROR(w[i-2],61) ^ (w[i-2] >> 6);
        w[i] = w[i-16] + s0 + w[i-7] + s1;
    }
    a=h[0]; b=h[1]; c=h[2]; d=h[3]; e=h[4]; f=h[5]; g=h[6]; hh=h[7];
    for (int i = 0; i < 80; i++) {
        uint64_t S1 = ROR(e,14) ^ ROR(e,18) ^ ROR(e,41);
        uint64_t ch = (e & f) ^ (~e & g);
        uint64_t t1 = hh + S1 + ch + K512[i] + w[i];
        uint64_t S0 = ROR(a,28) ^ ROR(a,34) ^ ROR(a,39);
        uint64_t mj = (a & b) ^ (a & c) ^ (b & c);
        uint64_t t2 = S0 + mj;
        hh=g; g=f; f=e; e=d+t1; d=c; c=b; b=a; a=t1+t2;
    }
    h[0]+=a; h[1]+=b; h[2]+=c; h[3]+=d; h[4]+=e; h[5]+=f; h[6]+=g; h[7]+=hh;
}

/* SHA-512 of a byte string (len < 2^32), 64-byte digest */
static void sha512(const uint8_t *msg, size_t len, uint8_t out[64]) {
    uint64_t h[8] = {0x6a09e667f3bcc908ULL,0xbb67ae8584caa73bULL,0x3c6ef372fe94f82bULL,0xa54ff53a5f1d36f1ULL,
                     0x510e527fade682d1ULL,0x9b05688c2b3e6c1fULL,0x1f83d9abfb41bd6bULL,0x5be0cd19137e2179ULL};
    size_t total = ((len + 17 + 127) / 128) * 128;     /* padded length */
    uint8_t *buf = calloc(total, 1);
    memcpy(buf, msg, len);
    buf[len] = 0x80;
    uint64_t bits = (uint64_t)len * 8;                  /* 128-bit length, upper half is 0 */
    for (int i = 0; i < 8; i++) buf[total - 1 - i] = (uint8_t)(bits >> (8 * i));
    for (size_t off = 0; off < total; off += 128) sha512_block(h, buf + off);
    free(buf);
    for (int i = 0; i < 8; i++)
        for (int j = 0; j < 8; j++) out[i * 8 + j] = (uint8_t)(h[i] >> (56 - 8 * j));
}

/* ===================== Part 3: AES'-256 ===================== */
/* Field F2[x]/(x^8+x^4+x^3+x^2+1) : poly 0x11D. Addition is XOR. */
static uint8_t gmul(uint8_t a, uint8_t b) {
    uint16_t r = 0, x = a;
    while (b) { if (b & 1) r ^= x; x <<= 1; if (x & 0x100) x ^= 0x11D; b >>= 1; }
    return (uint8_t)r;
}
static uint8_t ginv(uint8_t a) {            /* multiplicative inverse by search */
    for (int i = 1; i < 256; i++) if (gmul(a, (uint8_t)i) == 1) return (uint8_t)i;
    return 0;
}

/* Standard AES S-box (Figure 1) */
static const uint8_t SBOX[256] = {
0x63,0x7C,0x77,0x7B,0xF2,0x6B,0x6F,0xC5,0x30,0x01,0x67,0x2B,0xFE,0xD7,0xAB,0x76,
0xCA,0x82,0xC9,0x7D,0xFA,0x59,0x47,0xF0,0xAD,0xD4,0xA2,0xAF,0x9C,0xA4,0x72,0xC0,
0xB7,0xFD,0x93,0x26,0x36,0x3F,0xF7,0xCC,0x34,0xA5,0xE5,0xF1,0x71,0xD8,0x31,0x15,
0x04,0xC7,0x23,0xC3,0x18,0x96,0x05,0x9A,0x07,0x12,0x80,0xE2,0xEB,0x27,0xB2,0x75,
0x09,0x83,0x2C,0x1A,0x1B,0x6E,0x5A,0xA0,0x52,0x3B,0xD6,0xB3,0x29,0xE3,0x2F,0x84,
0x53,0xD1,0x00,0xED,0x20,0xFC,0xB1,0x5B,0x6A,0xCB,0xBE,0x39,0x4A,0x4C,0x58,0xCF,
0xD0,0xEF,0xAA,0xFB,0x43,0x4D,0x33,0x85,0x45,0xF9,0x02,0x7F,0x50,0x3C,0x9F,0xA8,
0x51,0xA3,0x40,0x8F,0x92,0x9D,0x38,0xF5,0xBC,0xB6,0xDA,0x21,0x10,0xFF,0xF3,0xD2,
0xCD,0x0C,0x13,0xEC,0x5F,0x97,0x44,0x17,0xC4,0xA7,0x7E,0x3D,0x64,0x5D,0x19,0x73,
0x60,0x81,0x4F,0xDC,0x22,0x2A,0x90,0x88,0x46,0xEE,0xB8,0x14,0xDE,0x5E,0x0B,0xDB,
0xE0,0x32,0x3A,0x0A,0x49,0x06,0x24,0x5C,0xC2,0xD3,0xAC,0x62,0x91,0x95,0xE4,0x79,
0xE7,0xC8,0x37,0x6D,0x8D,0xD5,0x4E,0xA9,0x6C,0x56,0xF4,0xEA,0x65,0x7A,0xAE,0x08,
0xBA,0x78,0x25,0x2E,0x1C,0xA6,0xB4,0xC6,0xE8,0xDD,0x74,0x1F,0x4B,0xBD,0x8B,0x8A,
0x70,0x3E,0xB5,0x66,0x48,0x03,0xF6,0x0E,0x61,0x35,0x57,0xB9,0x86,0xC1,0x1D,0x9E,
0xE1,0xF8,0x98,0x11,0x69,0xD9,0x8E,0x94,0x9B,0x1E,0x87,0xE9,0xCE,0x55,0x28,0xDF,
0x8C,0xA1,0x89,0x0D,0xBF,0xE6,0x42,0x68,0x41,0x99,0x2D,0x0F,0xB0,0x54,0xBB,0x16};

static uint8_t SB2[256], ISB2[256];    /* Subbyte' and its inverse */
static uint8_t MC[4][4], IMC[4][4];    /* Mixcolumn' matrix M and its true inverse */

/* Build Subbyte'(x) = Sub((111*x) + 212) and the MixColumn matrices. */
static void aes_init(void) {
    for (int x = 0; x < 256; x++) {
        SB2[x] = SBOX[gmul(111, (uint8_t)x) ^ 212];
        ISB2[SB2[x]] = (uint8_t)x;
    }
    static const uint8_t row[4] = {1, 2, 3, 5};   /* M: each row is the previous one rotated right */
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++) MC[i][j] = row[(j - i + 4) % 4];
    /* The assignment's M^-1 = circ(5E,44,54,5F) satisfies M*M^-1 = 0x55*I in this field
       (not I), so we scale it by 0x55^-1 to get the genuine inverse (first row FF A6 1B E5). */
    static const uint8_t irow[4] = {0x5E, 0x44, 0x54, 0x5F};
    uint8_t s = ginv(0x55);
    for (int i = 0; i < 4; i++) for (int j = 0; j < 4; j++)
        IMC[i][j] = gmul(irow[(j - i + 4) % 4], s);
}

/* AES-256 key schedule: 60 words, Subword uses Subbyte' */
static void key_expand(const uint8_t key[32], uint8_t rk[240]) {
    memcpy(rk, key, 32);
    uint8_t rcon = 1;
    for (int i = 8; i < 60; i++) {
        uint8_t t[4]; memcpy(t, rk + 4 * (i - 1), 4);
        if (i % 8 == 0) {                       /* RotWord, SubWord', Rcon */
            uint8_t u = t[0]; t[0] = t[1]; t[1] = t[2]; t[2] = t[3]; t[3] = u;
            for (int j = 0; j < 4; j++) t[j] = SB2[t[j]];
            t[0] ^= rcon; rcon = gmul(rcon, 2);
        } else if (i % 8 == 4) {                /* extra SubWord' for AES-256 */
            for (int j = 0; j < 4; j++) t[j] = SB2[t[j]];
        }
        for (int j = 0; j < 4; j++) rk[4 * i + j] = rk[4 * (i - 8) + j] ^ t[j];
    }
}

static void add_rk(uint8_t s[16], const uint8_t *rk) { for (int i = 0; i < 16; i++) s[i] ^= rk[i]; }
static void sub_bytes(uint8_t s[16], const uint8_t *t) { for (int i = 0; i < 16; i++) s[i] = t[s[i]]; }
/* state is column-major: s[4*c + r] */
static void shift_rows(uint8_t s[16], int inv) {
    uint8_t t[16];
    for (int c = 0; c < 4; c++) for (int r = 0; r < 4; r++)
        t[4 * c + r] = s[4 * ((inv ? c - r + 4 : c + r) % 4) + r];
    memcpy(s, t, 16);
}
static void mix_columns(uint8_t s[16], uint8_t m[4][4]) {
    for (int c = 0; c < 4; c++) {
        uint8_t o[4];
        for (int i = 0; i < 4; i++) {
            o[i] = 0;
            for (int j = 0; j < 4; j++) o[i] ^= gmul(m[i][j], s[4 * c + j]);
        }
        memcpy(s + 4 * c, o, 4);
    }
}

/* One-block AES'-256 encryption (14 rounds) */
static void aes_enc(const uint8_t in[16], const uint8_t key[32], uint8_t out[16]) {
    uint8_t rk[240], s[16]; key_expand(key, rk);
    memcpy(s, in, 16); add_rk(s, rk);
    for (int r = 1; r <= 14; r++) {
        sub_bytes(s, SB2); shift_rows(s, 0);
        if (r < 14) mix_columns(s, MC);
        add_rk(s, rk + 16 * r);
    }
    memcpy(out, s, 16);
}
/* One-block AES'-256 decryption */
static void aes_dec(const uint8_t in[16], const uint8_t key[32], uint8_t out[16]) {
    uint8_t rk[240], s[16]; key_expand(key, rk);
    memcpy(s, in, 16);
    for (int r = 14; r >= 1; r--) {
        add_rk(s, rk + 16 * r);
        if (r < 14) mix_columns(s, IMC);
        shift_rows(s, 1); sub_bytes(s, ISB2);
    }
    add_rk(s, rk);
    memcpy(out, s, 16);
}

/* Triple-AES'-512: key = K1||K2 (32 bytes each). C = E_K1( D_K2( E_K1(M) ) ) */
static void t_enc(const uint8_t m[16], const uint8_t K[64], uint8_t c[16]) {
    uint8_t a[16], b[16];
    aes_enc(m, K, a); aes_dec(a, K + 32, b); aes_enc(b, K, c);
}
static void t_dec(const uint8_t c[16], const uint8_t K[64], uint8_t m[16]) {
    uint8_t a[16], b[16];
    aes_dec(c, K, a); aes_enc(a, K + 32, b); aes_dec(b, K, m);
}

/* MAC = SHA512( (K xor 125) || SHA512( (K xor 215) || M ) ) */
static void mac(const uint8_t K[64], const uint8_t M[16], uint8_t out[64]) {
    uint8_t inner_in[64 + 16], inner[64], outer_in[64 + 64];
    for (int i = 0; i < 64; i++) { inner_in[i] = K[i] ^ 215; outer_in[i] = K[i] ^ 125; }
    memcpy(inner_in + 64, M, 16);
    sha512(inner_in, 80, inner);
    memcpy(outer_in + 64, inner, 64);
    sha512(outer_in, 128, out);
}

static void print_bytes(const char *label, const uint8_t *b, int n) {
    printf("%s =", label);
    for (int i = 0; i < n; i++) printf(" %02x", b[i]);
    printf("\n");
}

int main(void) {
    aes_init();
    srand((unsigned)time(NULL));

    /* Step 3: random point alpha on the curve */
    Pt alpha = random_point();
    printf("alpha = (%d, %d)\n", alpha.x, alpha.y);

    /* Step 5: private keys in [1, 2^31]; re-ask if nA*nB*alpha is the point at infinity */
    unsigned long long nA, nB; Pt SK;
    for (;;) {
        printf("Enter Alice's private key nA (1..2147483648): ");
        if (scanf("%llu", &nA) != 1) return 1;
        printf("Enter Bob's private key nB (1..2147483648): ");
        if (scanf("%llu", &nB) != 1) return 1;
        if (nA < 1 || nA > 2147483648ULL || nB < 1 || nB > 2147483648ULL) { printf("Key out of range.\n"); continue; }
        /* Step 6: Diffie-Hellman. Alice sends PA = nA*alpha, Bob sends PB = nB*alpha */
        Pt PA = ec_mul(nA, alpha), PB = ec_mul(nB, alpha);
        Pt SA = ec_mul(nA, PB), SB = ec_mul(nB, PA);   /* both equal nA*nB*alpha */
        if (SA.inf || SB.inf || SA.x != SB.x || SA.y != SB.y) {
            printf("Shared secret is the point at infinity (no coordinates); choose other keys.\n");
            continue;
        }
        SK = SA; break;
    }
    printf("SK = (%d, %d)\n", SK.x, SK.y);

    /* Steps 7-9: K = SHA-512(x1 || y1); coordinates encoded as 2-byte big-endian each */
    uint8_t xy[4] = {(uint8_t)(SK.x >> 8), (uint8_t)SK.x, (uint8_t)(SK.y >> 8), (uint8_t)SK.y};
    uint8_t KA[64], KB[64];
    sha512(xy, 4, KA);   /* Alice */
    sha512(xy, 4, KB);   /* Bob   */
    print_bytes("KA", KA, 64);
    print_bytes("KB", KB, 64);

    /* Step 10: Alice's 128-bit message, 16 hex bytes */
    uint8_t MA[16];
    printf("Enter MA (16 space separated hex bytes): ");
    for (int i = 0; i < 16; i++) {
        unsigned v; if (scanf("%x", &v) != 1 || v > 255) { printf("Bad input.\n"); return 1; }
        MA[i] = (uint8_t)v;
    }

    /* Steps 11-14: Alice encrypts and MACs */
    uint8_t CA[16], MACA[64];
    t_enc(MA, KA, CA);
    mac(KA, MA, MACA);
    print_bytes("CA", CA, 16);
    print_bytes("MACA", MACA, 64);

    /* Steps 15-18: Bob decrypts and recomputes MAC */
    uint8_t MB[16], MACB[64];
    t_dec(CA, KB, MB);
    mac(KB, MB, MACB);
    print_bytes("MB", MB, 16);
    print_bytes("MACB", MACB, 64);

    printf("KA==KB: %s, MA==MB: %s, MACA==MACB: %s\n",
           memcmp(KA, KB, 64) == 0 ? "yes" : "NO",
           memcmp(MA, MB, 16) == 0 ? "yes" : "NO",
           memcmp(MACA, MACB, 64) == 0 ? "yes" : "NO");
    return 0;
}
