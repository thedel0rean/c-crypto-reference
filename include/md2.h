#ifndef REFCRYPTO_MD2_H
#define REFCRYPTO_MD2_H

#include <stddef.h>
#include <stdint.h>

#define MD2_DIGEST_SIZE 16

typedef struct {
    uint8_t state[48];
    uint8_t checksum[16];
    uint8_t buffer[16];
    size_t buffer_len;
} md2_ctx;

void md2_init(md2_ctx *ctx);
void md2_update(md2_ctx *ctx, const uint8_t *data, size_t length);
void md2_final(md2_ctx *ctx, uint8_t digest[MD2_DIGEST_SIZE]);
void md2(const uint8_t *data, size_t length,
         uint8_t digest[MD2_DIGEST_SIZE]);

#endif
