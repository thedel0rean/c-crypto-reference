#ifndef REFCRYPTO_BASE64_H
#define REFCRYPTO_BASE64_H

#include <stddef.h>
#include <stdint.h>

size_t base64_encoded_size(size_t input_len);
size_t base64_decoded_max_size(size_t input_len);

/*
 * encode writes a trailing NUL, while out_len excludes it.
 * decode accepts ASCII whitespace. Both functions return 0 on success.
 */
int base64_encode(const uint8_t *input, size_t input_len,
                  char *output, size_t output_size, size_t *out_len);
int base64_decode(const char *input, size_t input_len,
                  uint8_t *output, size_t output_size, size_t *out_len);

#endif
