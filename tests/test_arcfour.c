#include "arcfour.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    static const uint8_t key[] = "Key";
    static const uint8_t plaintext[] = "Plaintext";
    static const uint8_t expected[] = {
        0xbb,0xf3,0x16,0xe8,0xd9,0x40,0xaf,0x0a,0xd3
    };
    arcfour_ctx ctx;
    uint8_t encrypted[sizeof(plaintext) - 1];
    uint8_t decrypted[sizeof(plaintext) - 1];

    if (arcfour_init(&ctx, key, sizeof(key) - 1) != 0) return 1;
    arcfour_crypt(&ctx, plaintext, encrypted, sizeof(encrypted));
    if (memcmp(encrypted, expected, sizeof(expected)) != 0) {
        fprintf(stderr, "ARCFOUR encryption test failed\n");
        return 1;
    }

    arcfour_init(&ctx, key, sizeof(key) - 1);
    arcfour_crypt(&ctx, encrypted, decrypted, sizeof(decrypted));
    if (memcmp(decrypted, plaintext, sizeof(decrypted)) != 0) {
        fprintf(stderr, "ARCFOUR decryption test failed\n");
        return 1;
    }

    puts("ARCFOUR tests passed");
    return 0;
}
