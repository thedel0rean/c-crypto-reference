#ifndef REFCRYPTO_AES_H
#define REFCRYPTO_AES_H

#include <stddef.h>
#include <stdint.h>

#define AES_BLOCK_SIZE 16

typedef struct {
    uint8_t round_keys[240];
    unsigned int rounds;
} aes_ctx;

/* key_len may be 16, 24, or 32 bytes. Returns 0 on success. */
int aes_init(aes_ctx *ctx, const uint8_t *key, size_t key_len);
void aes_encrypt_block(const aes_ctx *ctx,
                       const uint8_t input[AES_BLOCK_SIZE],
                       uint8_t output[AES_BLOCK_SIZE]);
void aes_decrypt_block(const aes_ctx *ctx,
                       const uint8_t input[AES_BLOCK_SIZE],
                       uint8_t output[AES_BLOCK_SIZE]);

#endif
