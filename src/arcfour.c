#include "arcfour.h"

int arcfour_init(arcfour_ctx *ctx, const uint8_t *key, size_t key_len)
{
    unsigned int n;
    uint8_t j = 0;

    if (ctx == NULL || key == NULL || key_len == 0) {
        return -1;
    }

    for (n = 0; n < 256; ++n) {
        ctx->s[n] = (uint8_t)n;
    }

    /* Key-scheduling algorithm (KSA). */
    for (n = 0; n < 256; ++n) {
        uint8_t tmp;
        j = (uint8_t)(j + ctx->s[n] + key[n % key_len]);
        tmp = ctx->s[n];
        ctx->s[n] = ctx->s[j];
        ctx->s[j] = tmp;
    }

    ctx->i = 0;
    ctx->j = 0;
    return 0;
}

void arcfour_crypt(arcfour_ctx *ctx,
                   const uint8_t *input,
                   uint8_t *output,
                   size_t length)
{
    size_t n;

    for (n = 0; n < length; ++n) {
        uint8_t tmp;
        uint8_t k;

        ctx->i = (uint8_t)(ctx->i + 1);
        ctx->j = (uint8_t)(ctx->j + ctx->s[ctx->i]);
        tmp = ctx->s[ctx->i];
        ctx->s[ctx->i] = ctx->s[ctx->j];
        ctx->s[ctx->j] = tmp;
        k = ctx->s[(uint8_t)(ctx->s[ctx->i] + ctx->s[ctx->j])];
        output[n] = (uint8_t)(input[n] ^ k);
    }
}
