
#include <REG51.H>
#include <stdio.h>

/* --- Permutation arrays --- */
#define IP_SIZE     8
#define IP_INV_SIZE 8
#define P10_SIZE    10
#define P8_SIZE     8
#define EP_SIZE     8

const unsigned char P10[P10_SIZE]   = {3, 5, 2, 7, 4,10, 1, 9, 8, 6};
const unsigned char P8[P8_SIZE]     = {6, 3, 7, 4, 8, 5,10, 9};
const unsigned char IP1[IP_SIZE]    = {2, 6, 3, 1, 4, 8, 5, 7};
const unsigned char IP_INV[IP_INV_SIZE] = {4, 1, 3, 5, 7, 2, 8, 6};  // Correct inverse of IP
const unsigned char EP[EP_SIZE]     = {4, 1, 2, 3, 2, 3, 4, 1};
const unsigned char P4[4]           = {2, 4, 3, 1};

/* --- S-boxes --- */
const unsigned char S0[4][4] = {
  {1,0,3,2}, {3,2,1,0}, {0,2,1,3}, {3,1,3,2}
};
const unsigned char S1[4][4] = {
  {0,1,2,3}, {2,0,1,3}, {3,0,1,0}, {2,1,0,3}
};

/* --- 8-bit permutation (IP/IP_INV) --- */
unsigned char permute8(unsigned char input, const unsigned char *perm, unsigned char n) {
    unsigned char i, output = 0;
    for(i = 0; i < n; i++) {
        output <<= 1;
        output |= (input >> (8 - perm[i])) & 0x01;
    }
    return output;
}

/* --- 10-bit permutation (P10) --- */
unsigned short permute10(unsigned short input) {
    unsigned char i;
    unsigned short output = 0;
    for(i = 0; i < P10_SIZE; i++) {
        output <<= 1;
        output |= (input >> (10 - P10[i])) & 0x01;
    }
    return output;
}

/* --- 10-to-8 bit permutation (P8) --- */
unsigned char permute10to8(unsigned short input, const unsigned char *perm) {
    unsigned char i, output = 0;
    for(i = 0; i < P8_SIZE; i++) {
        output <<= 1;
        output |= (input >> (10 - perm[i])) & 0x01;
    }
    return output;
}

/* --- 4-bit permutation (P4) --- */
unsigned char permute4(unsigned char input, const unsigned char *perm) {
    unsigned char i, output = 0;
    for(i = 0; i < 4; i++) {
        output <<= 1;
        output |= (input >> (4 - perm[i])) & 0x01;
    }
    return output;
}

/* --- Left rotate 5 bits --- */
unsigned char left_shift_5(unsigned char val, unsigned char shifts) {
    val &= 0x1F;
    return ((val << shifts) | (val >> (5 - shifts))) & 0x1F;
}

/* --- Generate subkeys K1, K2 --- */
void generate_keys(unsigned short key, unsigned char *K1, unsigned char *K2) {
    unsigned short perm;
    unsigned char left, right;

    key &= 0x03FF;            // use only 10 bits
    perm = permute10(key);
    left  = (perm >> 5) & 0x1F;
    right = perm & 0x1F;

    // Round 1 shifts and P8
    left  = left_shift_5(left, 1);
    right = left_shift_5(right, 1);
    *K1   = permute10to8((left << 5) | right, P8);

    // Round 2 shifts and P8
    left  = left_shift_5(left, 2);
    right = left_shift_5(right, 2);
    *K2   = permute10to8((left << 5) | right, P8);
}

/* --- Expand & permute 4?8 bits (EP) --- */
unsigned char expand_permute(unsigned char half) {
    unsigned char i, output = 0;
    for(i = 0; i < EP_SIZE; i++) {
        output <<= 1;
        output |= (half >> (4 - EP[i])) & 0x01;
    }
    return output;
}

/* --- S-box lookup --- */
unsigned char sbox_lookup(unsigned char input, const unsigned char sbox[4][4]) {
    unsigned char row = ((input & 0x08) >> 2) | (input & 0x01);
    unsigned char col = (input >> 1) & 0x03;
    return sbox[row][col];
}

/* --- Fk function --- */
unsigned char fk(unsigned char left, unsigned char right, unsigned char subkey) {
    unsigned char expd  = expand_permute(right);
    unsigned char temp  = expd ^ subkey;
    unsigned char l4    = (temp >> 4) & 0x0F;
    unsigned char r4    = temp & 0x0F;
    unsigned char s0v   = sbox_lookup(l4, S0);
    unsigned char s1v   = sbox_lookup(r4, S1);
    unsigned char comb  = (s0v << 2) | s1v;
    return left ^ permute4(comb, P4);
}

/* --- S-DES encryption of one byte --- */
unsigned char sdes_encrypt(unsigned char pt, unsigned short key) {
    unsigned char K1, K2;
    unsigned char ip, l, r, t, l2, r2, t2, pre;

    generate_keys(key, &K1, &K2);

    // Initial permutation
    ip = permute8(pt, IP1, IP_SIZE);
    l  = (ip >> 4) & 0x0F;
    r  = ip & 0x0F;

    // Round 1
    t  = fk(l, r, K1);
    l2 = r;
    r2 = t;

    // Round 2
    t2 = fk(l2, r2, K2);
    pre = (t2 << 4) | r2;

    // Inverse IP
    return permute8(pre, IP_INV, IP_INV_SIZE);
}

/* --- Main for 8051 --- */
void main(void) {
    unsigned char plaintext  = 0x6B;   // input byte
    unsigned short key       = 0x28E;  // 10-bit key 1010001110
    unsigned char ciphertext;

    ciphertext = sdes_encrypt(plaintext, key);
    P1 = ciphertext;  // expected 0x6F
    while(1);
}