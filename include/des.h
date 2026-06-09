#ifndef REFCRYPTO_DES_H
#define REFCRYPTO_DES_H

#include <stdint.h>

#define DES_BLOCK_SIZE 8
#define DES_KEY_SIZE 8

typedef struct {
    uint64_t subkeys[16]; /* Low 48 bits are used. */
} des_ctx;

void des_init(des_ctx *ctx, const uint8_t key[DES_KEY_SIZE]);
void des_encrypt_block(const des_ctx *ctx,
                       const uint8_t input[DES_BLOCK_SIZE],
                       uint8_t output[DES_BLOCK_SIZE]);
void des_decrypt_block(const des_ctx *ctx,
                       const uint8_t input[DES_BLOCK_SIZE],
                       uint8_t output[DES_BLOCK_SIZE]);

#endif
