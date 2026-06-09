#ifndef REFCRYPTO_MD5_H
#define REFCRYPTO_MD5_H

#include <stddef.h>
#include <stdint.h>

#define MD5_DIGEST_SIZE 16

typedef struct {
    uint32_t state[4];
    uint64_t total_len;
    uint8_t buffer[64];
    size_t buffer_len;
} md5_ctx;

void md5_init(md5_ctx *ctx);
void md5_update(md5_ctx *ctx, const uint8_t *data, size_t length);
void md5_final(md5_ctx *ctx, uint8_t digest[MD5_DIGEST_SIZE]);
void md5(const uint8_t *data, size_t length,
         uint8_t digest[MD5_DIGEST_SIZE]);

#endif
