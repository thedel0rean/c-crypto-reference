#include "sha1.h"

#include <string.h>

static uint32_t rotate_left(uint32_t x, unsigned int n)
{
    return (x << n) | (x >> (32 - n));
}

static uint32_t load_be32(const uint8_t *p)
{
    return ((uint32_t)p[0] << 24) |
           ((uint32_t)p[1] << 16) |
           ((uint32_t)p[2] << 8) |
           (uint32_t)p[3];
}

static void store_be32(uint8_t *p, uint32_t x)
{
    p[0] = (uint8_t)(x >> 24);
    p[1] = (uint8_t)(x >> 16);
    p[2] = (uint8_t)(x >> 8);
    p[3] = (uint8_t)x;
}

static void sha1_process(sha1_ctx *ctx, const uint8_t block[64])
{
    uint32_t w[80];
    uint32_t a = ctx->state[0];
    uint32_t b = ctx->state[1];
    uint32_t c = ctx->state[2];
    uint32_t d = ctx->state[3];
    uint32_t e = ctx->state[4];
    unsigned int i;

    for (i = 0; i < 16; ++i) {
        w[i] = load_be32(block + i * 4);
    }
    for (i = 16; i < 80; ++i) {
        w[i] = rotate_left(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    }

    for (i = 0; i < 80; ++i) {
        uint32_t f;
        uint32_t k;
        uint32_t temp;

        if (i < 20) {
            f = (b & c) | (~b & d);
            k = 0x5a827999;
        } else if (i < 40) {
            f = b ^ c ^ d;
            k = 0x6ed9eba1;
        } else if (i < 60) {
            f = (b & c) | (b & d) | (c & d);
            k = 0x8f1bbcdc;
        } else {
            f = b ^ c ^ d;
            k = 0xca62c1d6;
        }

        temp = rotate_left(a, 5) + f + e + k + w[i];
        e = d;
        d = c;
        c = rotate_left(b, 30);
        b = a;
        a = temp;
    }

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
}

void sha1_init(sha1_ctx *ctx)
{
    ctx->state[0] = 0x67452301;
    ctx->state[1] = 0xefcdab89;
    ctx->state[2] = 0x98badcfe;
    ctx->state[3] = 0x10325476;
    ctx->state[4] = 0xc3d2e1f0;
    ctx->total_len = 0;
    ctx->buffer_len = 0;
}

void sha1_update(sha1_ctx *ctx, const uint8_t *data, size_t length)
{
    ctx->total_len += length;

    while (length != 0) {
        size_t amount = 64 - ctx->buffer_len;
        if (amount > length) amount = length;
        memcpy(ctx->buffer + ctx->buffer_len, data, amount);
        ctx->buffer_len += amount;
        data += amount;
        length -= amount;

        if (ctx->buffer_len == 64) {
            sha1_process(ctx, ctx->buffer);
            ctx->buffer_len = 0;
        }
    }
}

void sha1_final(sha1_ctx *ctx, uint8_t digest[SHA1_DIGEST_SIZE])
{
    uint64_t bit_len = ctx->total_len * 8;
    uint8_t padding[64] = { 0x80 };
    uint8_t length_bytes[8];
    size_t pad_len;
    unsigned int i;

    for (i = 0; i < 8; ++i) {
        length_bytes[7 - i] = (uint8_t)(bit_len >> (i * 8));
    }
    pad_len = ctx->buffer_len < 56
        ? 56 - ctx->buffer_len
        : 120 - ctx->buffer_len;
    sha1_update(ctx, padding, pad_len);
    sha1_update(ctx, length_bytes, 8);

    for (i = 0; i < 5; ++i) {
        store_be32(digest + i * 4, ctx->state[i]);
    }
}

void sha1(const uint8_t *data, size_t length,
          uint8_t digest[SHA1_DIGEST_SIZE])
{
    sha1_ctx ctx;
    sha1_init(&ctx);
    sha1_update(&ctx, data, length);
    sha1_final(&ctx, digest);
}
