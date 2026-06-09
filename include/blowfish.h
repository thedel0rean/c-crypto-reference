#ifndef REFCRYPTO_BLOWFISH_H
#define REFCRYPTO_BLOWFISH_H

#include <stddef.h>
#include <stdint.h>

#define BLOWFISH_BLOCK_SIZE 8

typedef struct {
    uint32_t p[18];
    uint32_t s[4][256];
} blowfish_ctx;

/* Blowfish accepts keys from 1 through 56 bytes. Returns 0 on success. */
int blowfish_init(blowfish_ctx *ctx, const uint8_t *key, size_t key_len);
void blowfish_encrypt_block(const blowfish_ctx *ctx,
                            const uint8_t input[BLOWFISH_BLOCK_SIZE],
                            uint8_t output[BLOWFISH_BLOCK_SIZE]);
void blowfish_decrypt_block(const blowfish_ctx *ctx,
                            const uint8_t input[BLOWFISH_BLOCK_SIZE],
                            uint8_t output[BLOWFISH_BLOCK_SIZE]);

#endif
