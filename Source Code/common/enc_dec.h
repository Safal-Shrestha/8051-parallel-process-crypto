#include <REG51.H>

// Define Keys
unsigned int key = 0x2EA; //main key

unsigned char K1 = 0;
unsigned char K2 = 0;

// Permutation Arrays (1-based positions)
const unsigned char P10[]  = {3, 5, 2, 7, 4, 10, 1, 9, 8, 6};
const unsigned char P8[]   = {6, 3, 7, 4, 8, 5, 10, 9};
const unsigned char InP[]  = {2, 6, 3, 1, 4, 8, 5, 7};
const unsigned char InPI[] = {4, 1, 3, 5, 7, 2, 8, 6};
const unsigned char EP[]   = {4, 1, 2, 3, 2, 3, 4, 1};
const unsigned char P4[]   = {2, 4, 3, 1};

// S-boxes
const unsigned char S0[4][4] = {
    {1, 0, 3, 2},
    {3, 2, 1, 0},
    {0, 2, 1, 3},
    {3, 1, 3, 2}
};

const unsigned char S1[4][4] = {
    {0, 1, 2, 3},
    {2, 0, 1, 3},
    {3, 0, 1, 2},
    {2, 1, 0, 3}
};

// Simplified and corrected permutation function
unsigned char permute_bits(unsigned int input, const unsigned char *perm, unsigned char output_bits, unsigned char input_bits) {
    unsigned char result = 0;
    unsigned char i;
    
    for (i = 0; i < output_bits; i++) {
        // Get the bit position (convert from 1-based to 0-based)
        unsigned char pos = perm[i] - 1;
        
        // Extract the bit from input and place it in result
        if (input & (1 << (input_bits - 1 - pos))) {
            result |= (1 << (output_bits - 1 - i));
        }
    }
    return result;
}

// Function F used in fK
unsigned char F(unsigned char R, unsigned char K) {
    unsigned char t, t0, t1, row, col;
    
    // Apply EP permutation and XOR with key
    t = permute_bits(R, EP, 8, 4) ^ K;
    
    // Split into two 4-bit halves
    t0 = (t >> 4) & 0x0F;
    t1 = t & 0x0F;
    
    // S0 substitution
    row = ((t0 & 0x08) >> 2) | (t0 & 0x01);
    col = (t0 >> 1) & 0x03;
    t0 = S0[row][col];
    
    // S1 substitution
    row = ((t1 & 0x08) >> 2) | (t1 & 0x01);
    col = (t1 >> 1) & 0x03;
    t1 = S1[row][col];
    
    // Apply P4 permutation
    return permute_bits((t0 << 2) | t1, P4, 4, 4);
}

// fK round
unsigned char fK(unsigned char m, unsigned char K) {
    unsigned char L, R;
    L = (m >> 4) & 0x0F;
    R = m & 0x0F;
    return ((L ^ F(R, K)) << 4) | R;
}

// Swap function
unsigned char SW(unsigned char x) {
    return ((x & 0x0F) << 4) | ((x >> 4) & 0x0F);
}

// Left shift function for 5-bit values
unsigned char leftShift5(unsigned char x, unsigned char shifts) {
    unsigned char i;
    for (i = 0; i < shifts; i++) {
        x = ((x << 1) | ((x & 0x10) >> 4)) & 0x1F;
    }
    return x;
}

// Generate K1 and K2 from 10-bit key
void generateKeys(unsigned int K) {
    unsigned char t1, t2;
    unsigned int temp;
    
    // Ensure key is 10-bit
    K = K & 0x3FF;
    
    // Apply P10 permutation
    temp = permute_bits(K, P10, 10, 10);
    
    // Split into two 5-bit halves
    t1 = (temp >> 5) & 0x1F;
    t2 = temp & 0x1F;
    
    // Left shift by 1 for K1
    t1 = leftShift5(t1, 1);
    t2 = leftShift5(t2, 1);
    K1 = permute_bits(((unsigned int)t1 << 5) | t2, P8, 8, 10);
    
    // Left shift by 2 more (total 3) for K2
    t1 = leftShift5(t1, 2);
    t2 = leftShift5(t2, 2);
    K2 = permute_bits(((unsigned int)t1 << 5) | t2, P8, 8, 10);
}

// Encryption
unsigned char encrypt(unsigned char m) {
    m = permute_bits(m, InP, 8, 8);
    m = fK(m, K1);
    m = SW(m);
    m = fK(m, K2);
    m = permute_bits(m, InPI, 8, 8);
    return m;
}

// Decryption
unsigned char decrypt(unsigned char m) {
    m = permute_bits(m, InP, 8, 8);
    m = fK(m, K2);  // Use K2 first for decryption
    m = SW(m);
    m = fK(m, K1);  // Then K1
    m = permute_bits(m, InPI, 8, 8);
    return m;
}