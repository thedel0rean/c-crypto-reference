#ifndef REFCRYPTO_ARCFOUR_H
#define REFCRYPTO_ARCFOUR_H

#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint8_t s[256];
    uint8_t i;
    uint8_t j;
} arcfour_ctx;

/* key_len must be at least 1. Returns 0 on success. */
int arcfour_init(arcfour_ctx *ctx, const uint8_t *key, size_t key_len);

/* ARCFOUR encrypts and decrypts with the same operation. */
void arcfour_crypt(arcfour_ctx *ctx,
                   const uint8_t *input,
                   uint8_t *output,
                   size_t length);

#endif
