#include "md2.h"

#include <string.h>

/* The substitution table from RFC 1319, derived from the digits of pi. */
static const uint8_t md2_s[256] = {
    41,46,67,201,162,216,124,1,61,54,84,161,236,240,6,19,
    98,167,5,243,192,199,115,140,152,147,43,217,188,76,130,202,
    30,155,87,60,253,212,224,22,103,66,111,24,138,23,229,18,
    190,78,196,214,218,158,222,73,160,251,245,142,187,47,238,122,
    169,104,121,145,21,178,7,63,148,194,16,137,11,34,95,33,
    128,127,93,154,90,144,50,39,53,62,204,231,191,247,151,3,
    255,25,48,179,72,165,181,209,215,94,146,42,172,86,170,198,
    79,184,56,210,150,164,125,182,118,252,107,226,156,116,4,241,
    69,157,112,89,100,113,135,32,134,91,207,101,230,45,168,2,
    27,96,37,173,174,176,185,246,28,70,97,105,52,64,126,15,
    85,71,163,35,221,81,175,58,195,92,249,206,186,197,234,38,
    44,83,13,110,133,40,132,9,211,223,205,244,65,129,77,82,
    106,220,55,200,108,193,171,250,36,225,123,8,12,189,177,74,
    120,136,149,139,227,99,232,109,233,203,213,254,59,0,29,57,
    242,239,183,14,102,88,208,228,166,119,114,248,235,117,75,10,
    49,68,80,180,143,237,31,26,219,153,141,51,159,17,131,20
};

static void md2_process(md2_ctx *ctx, const uint8_t block[16],
                        int update_checksum)
{
    unsigned int i;
    unsigned int round;
    uint8_t t = 0;

    for (i = 0; i < 16; ++i) {
        ctx->state[16 + i] = block[i];
        ctx->state[32 + i] = (uint8_t)(ctx->state[i] ^ block[i]);
    }

    for (round = 0; round < 18; ++round) {
        for (i = 0; i < 48; ++i) {
            ctx->state[i] ^= md2_s[t];
            t = ctx->state[i];
        }
        t = (uint8_t)(t + round);
    }

    if (update_checksum) {
        uint8_t l = ctx->checksum[15];
        for (i = 0; i < 16; ++i) {
            ctx->checksum[i] ^= md2_s[block[i] ^ l];
            l = ctx->checksum[i];
        }
    }
}

void md2_init(md2_ctx *ctx)
{
    memset(ctx, 0, sizeof(*ctx));
}

void md2_update(md2_ctx *ctx, const uint8_t *data, size_t length)
{
    while (length != 0) {
        size_t amount = 16 - ctx->buffer_len;
        if (amount > length) {
            amount = length;
        }
        memcpy(ctx->buffer + ctx->buffer_len, data, amount);
        ctx->buffer_len += amount;
        data += amount;
        length -= amount;

        if (ctx->buffer_len == 16) {
            md2_process(ctx, ctx->buffer, 1);
            ctx->buffer_len = 0;
        }
    }
}

void md2_final(md2_ctx *ctx, uint8_t digest[MD2_DIGEST_SIZE])
{
    uint8_t padding[16];
    uint8_t padding_len = (uint8_t)(16 - ctx->buffer_len);

    memset(padding, padding_len, padding_len);
    md2_update(ctx, padding, padding_len);
    md2_process(ctx, ctx->checksum, 0);
    memcpy(digest, ctx->state, MD2_DIGEST_SIZE);
}

void md2(const uint8_t *data, size_t length,
         uint8_t digest[MD2_DIGEST_SIZE])
{
    md2_ctx ctx;
    md2_init(&ctx);
    md2_update(&ctx, data, length);
    md2_final(&ctx, digest);
}
