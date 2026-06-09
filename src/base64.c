#include "base64.h"

static const char base64_alphabet[] =
    "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";

size_t base64_encoded_size(size_t input_len)
{
    return ((input_len + 2) / 3) * 4;
}

size_t base64_decoded_max_size(size_t input_len)
{
    return ((input_len + 3) / 4) * 3;
}

int base64_encode(const uint8_t *input, size_t input_len,
                  char *output, size_t output_size, size_t *out_len)
{
    size_t i = 0;
    size_t o = 0;
    size_t needed = base64_encoded_size(input_len);

    if (output == NULL || output_size < needed + 1 ||
        (input == NULL && input_len != 0)) {
        return -1;
    }

    while (i + 3 <= input_len) {
        uint32_t value = ((uint32_t)input[i] << 16) |
                         ((uint32_t)input[i + 1] << 8) |
                         input[i + 2];
        output[o++] = base64_alphabet[(value >> 18) & 63];
        output[o++] = base64_alphabet[(value >> 12) & 63];
        output[o++] = base64_alphabet[(value >> 6) & 63];
        output[o++] = base64_alphabet[value & 63];
        i += 3;
    }

    if (i < input_len) {
        uint32_t value = (uint32_t)input[i] << 16;
        output[o++] = base64_alphabet[(value >> 18) & 63];
        if (i + 1 < input_len) {
            value |= (uint32_t)input[i + 1] << 8;
            output[o++] = base64_alphabet[(value >> 12) & 63];
            output[o++] = base64_alphabet[(value >> 6) & 63];
            output[o++] = '=';
        } else {
            output[o++] = base64_alphabet[(value >> 12) & 63];
            output[o++] = '=';
            output[o++] = '=';
        }
    }

    output[o] = '\0';
    if (out_len != NULL) {
        *out_len = o;
    }
    return 0;
}

static int base64_value(unsigned char c)
{
    if (c >= 'A' && c <= 'Z') return c - 'A';
    if (c >= 'a' && c <= 'z') return c - 'a' + 26;
    if (c >= '0' && c <= '9') return c - '0' + 52;
    if (c == '+') return 62;
    if (c == '/') return 63;
    return -1;
}

static int is_space(unsigned char c)
{
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}

int base64_decode(const char *input, size_t input_len,
                  uint8_t *output, size_t output_size, size_t *out_len)
{
    int quartet[4];
    size_t q = 0;
    size_t o = 0;
    size_t i;
    int finished = 0;

    if (input == NULL || output == NULL) {
        return -1;
    }

    for (i = 0; i < input_len; ++i) {
        unsigned char c = (unsigned char)input[i];

        if (is_space(c)) {
            continue;
        }
        if (finished) {
            return -1;
        }
        if (c == '=') {
            quartet[q++] = -2;
        } else {
            int value = base64_value(c);
            if (value < 0) {
                return -1;
            }
            quartet[q++] = value;
        }

        if (q == 4) {
            uint32_t value;
            size_t bytes;

            if (quartet[0] < 0 || quartet[1] < 0 ||
                quartet[2] == -2 && quartet[3] != -2) {
                return -1;
            }
            if (quartet[2] == -2) {
                bytes = 1;
                quartet[2] = quartet[3] = 0;
                finished = 1;
            } else if (quartet[3] == -2) {
                bytes = 2;
                quartet[3] = 0;
                finished = 1;
            } else {
                bytes = 3;
            }
            if (o + bytes > output_size) {
                return -1;
            }

            value = ((uint32_t)quartet[0] << 18) |
                    ((uint32_t)quartet[1] << 12) |
                    ((uint32_t)quartet[2] << 6) |
                    (uint32_t)quartet[3];
            output[o++] = (uint8_t)(value >> 16);
            if (bytes > 1) output[o++] = (uint8_t)(value >> 8);
            if (bytes > 2) output[o++] = (uint8_t)value;
            q = 0;
        }
    }

    if (q != 0) {
        return -1;
    }
    if (out_len != NULL) {
        *out_len = o;
    }
    return 0;
}
