#include "des.h"

static const uint8_t initial_permutation[64] = {
    58,50,42,34,26,18,10,2,60,52,44,36,28,20,12,4,
    62,54,46,38,30,22,14,6,64,56,48,40,32,24,16,8,
    57,49,41,33,25,17,9,1,59,51,43,35,27,19,11,3,
    61,53,45,37,29,21,13,5,63,55,47,39,31,23,15,7
};

static const uint8_t final_permutation[64] = {
    40,8,48,16,56,24,64,32,39,7,47,15,55,23,63,31,
    38,6,46,14,54,22,62,30,37,5,45,13,53,21,61,29,
    36,4,44,12,52,20,60,28,35,3,43,11,51,19,59,27,
    34,2,42,10,50,18,58,26,33,1,41,9,49,17,57,25
};

static const uint8_t expansion_permutation[48] = {
    32,1,2,3,4,5,4,5,6,7,8,9,8,9,10,11,
    12,13,12,13,14,15,16,17,16,17,18,19,20,21,20,21,
    22,23,24,25,24,25,26,27,28,29,28,29,30,31,32,1
};

static const uint8_t p_permutation[32] = {
    16,7,20,21,29,12,28,17,1,15,23,26,5,18,31,10,
    2,8,24,14,32,27,3,9,19,13,30,6,22,11,4,25
};

static const uint8_t key_permutation[56] = {
    57,49,41,33,25,17,9,1,58,50,42,34,26,18,
    10,2,59,51,43,35,27,19,11,3,60,52,44,36,
    63,55,47,39,31,23,15,7,62,54,46,38,30,22,
    14,6,61,53,45,37,29,21,13,5,28,20,12,4
};

static const uint8_t compression_permutation[48] = {
    14,17,11,24,1,5,3,28,15,6,21,10,23,19,12,4,
    26,8,16,7,27,20,13,2,41,52,31,37,47,55,30,40,
    51,45,33,48,44,49,39,56,34,53,46,42,50,36,29,32
};

static const uint8_t key_shifts[16] = {
    1,1,2,2,2,2,2,2,1,2,2,2,2,2,2,1
};

static const uint8_t sboxes[8][64] = {
    {
        14,4,13,1,2,15,11,8,3,10,6,12,5,9,0,7,
        0,15,7,4,14,2,13,1,10,6,12,11,9,5,3,8,
        4,1,14,8,13,6,2,11,15,12,9,7,3,10,5,0,
        15,12,8,2,4,9,1,7,5,11,3,14,10,0,6,13
    },
    {
        15,1,8,14,6,11,3,4,9,7,2,13,12,0,5,10,
        3,13,4,7,15,2,8,14,12,0,1,10,6,9,11,5,
        0,14,7,11,10,4,13,1,5,8,12,6,9,3,2,15,
        13,8,10,1,3,15,4,2,11,6,7,12,0,5,14,9
    },
    {
        10,0,9,14,6,3,15,5,1,13,12,7,11,4,2,8,
        13,7,0,9,3,4,6,10,2,8,5,14,12,11,15,1,
        13,6,4,9,8,15,3,0,11,1,2,12,5,10,14,7,
        1,10,13,0,6,9,8,7,4,15,14,3,11,5,2,12
    },
    {
        7,13,14,3,0,6,9,10,1,2,8,5,11,12,4,15,
        13,8,11,5,6,15,0,3,4,7,2,12,1,10,14,9,
        10,6,9,0,12,11,7,13,15,1,3,14,5,2,8,4,
        3,15,0,6,10,1,13,8,9,4,5,11,12,7,2,14
    },
    {
        2,12,4,1,7,10,11,6,8,5,3,15,13,0,14,9,
        14,11,2,12,4,7,13,1,5,0,15,10,3,9,8,6,
        4,2,1,11,10,13,7,8,15,9,12,5,6,3,0,14,
        11,8,12,7,1,14,2,13,6,15,0,9,10,4,5,3
    },
    {
        12,1,10,15,9,2,6,8,0,13,3,4,14,7,5,11,
        10,15,4,2,7,12,9,5,6,1,13,14,0,11,3,8,
        9,14,15,5,2,8,12,3,7,0,4,10,1,13,11,6,
        4,3,2,12,9,5,15,10,11,14,1,7,6,0,8,13
    },
    {
        4,11,2,14,15,0,8,13,3,12,9,7,5,10,6,1,
        13,0,11,7,4,9,1,10,14,3,5,12,2,15,8,6,
        1,4,11,13,12,3,7,14,10,15,6,8,0,5,9,2,
        6,11,13,8,1,4,10,7,9,5,0,15,14,2,3,12
    },
    {
        13,2,8,4,6,15,11,1,10,9,3,14,5,0,12,7,
        1,15,13,8,10,3,7,4,12,5,6,11,0,14,9,2,
        7,11,4,1,9,12,14,2,0,6,10,13,15,3,5,8,
        2,1,14,7,4,10,8,13,15,12,9,0,3,5,6,11
    }
};

static uint64_t load_be64(const uint8_t p[8])
{
    uint64_t value = 0;
    unsigned int i;
    for (i = 0; i < 8; ++i) {
        value = (value << 8) | p[i];
    }
    return value;
}

static void store_be64(uint8_t p[8], uint64_t value)
{
    int i;
    for (i = 7; i >= 0; --i) {
        p[i] = (uint8_t)value;
        value >>= 8;
    }
}

/*
 * DES tables number bits from 1 at the most significant input bit.
 * This helper makes that notation visible in the implementation.
 */
static uint64_t permute(uint64_t input, const uint8_t *table,
                        unsigned int output_bits, unsigned int input_bits)
{
    uint64_t output = 0;
    unsigned int i;

    for (i = 0; i < output_bits; ++i) {
        output <<= 1;
        output |= (input >> (input_bits - table[i])) & 1;
    }
    return output;
}

static uint32_t des_function(uint32_t right, uint64_t subkey)
{
    uint64_t expanded = permute(right, expansion_permutation, 48, 32);
    uint64_t mixed = expanded ^ subkey;
    uint32_t substituted = 0;
    unsigned int box;

    for (box = 0; box < 8; ++box) {
        uint8_t six = (uint8_t)((mixed >> (42 - box * 6)) & 0x3f);
        uint8_t row = (uint8_t)(((six & 0x20) >> 4) | (six & 1));
        uint8_t column = (uint8_t)((six >> 1) & 0x0f);
        substituted = (substituted << 4) | sboxes[box][row * 16 + column];
    }

    return (uint32_t)permute(substituted, p_permutation, 32, 32);
}

void des_init(des_ctx *ctx, const uint8_t key[DES_KEY_SIZE])
{
    uint64_t permuted = permute(load_be64(key), key_permutation, 56, 64);
    uint32_t c = (uint32_t)((permuted >> 28) & 0x0fffffff);
    uint32_t d = (uint32_t)(permuted & 0x0fffffff);
    unsigned int round;

    for (round = 0; round < 16; ++round) {
        unsigned int shift = key_shifts[round];
        uint64_t combined;
        c = ((c << shift) | (c >> (28 - shift))) & 0x0fffffff;
        d = ((d << shift) | (d >> (28 - shift))) & 0x0fffffff;
        combined = ((uint64_t)c << 28) | d;
        ctx->subkeys[round] =
            permute(combined, compression_permutation, 48, 56);
    }
}

static void des_crypt_block(const des_ctx *ctx, const uint8_t input[8],
                            uint8_t output[8], int decrypt)
{
    uint64_t block = permute(load_be64(input), initial_permutation, 64, 64);
    uint32_t left = (uint32_t)(block >> 32);
    uint32_t right = (uint32_t)block;
    unsigned int round;

    for (round = 0; round < 16; ++round) {
        unsigned int key_index = decrypt ? 15 - round : round;
        uint32_t next_left = right;
        right = left ^ des_function(right, ctx->subkeys[key_index]);
        left = next_left;
    }

    block = ((uint64_t)right << 32) | left;
    block = permute(block, final_permutation, 64, 64);
    store_be64(output, block);
}

void des_encrypt_block(const des_ctx *ctx, const uint8_t input[8],
                       uint8_t output[8])
{
    des_crypt_block(ctx, input, output, 0);
}

void des_decrypt_block(const des_ctx *ctx, const uint8_t input[8],
                       uint8_t output[8])
{
    des_crypt_block(ctx, input, output, 1);
}
