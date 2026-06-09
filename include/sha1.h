#ifndef REFCRYPTO_SHA1_H
#define REFCRYPTO_SHA1_H

#include <stddef.h>
#include <stdint.h>

#define SHA1_DIGEST_SIZE 20

typedef struct {
    uint32_t state[5];
    uint64_t total_len;
    uint8_t buffer[64];
    size_t buffer_len;
} sha1_ctx;

void sha1_init(sha1_ctx *ctx);
void sha1_update(sha1_ctx *ctx, const uint8_t *data, size_t length);
void sha1_final(sha1_ctx *ctx, uint8_t digest[SHA1_DIGEST_SIZE]);
void sha1(const uint8_t *data, size_t length,
          uint8_t digest[SHA1_DIGEST_SIZE]);

#endif
