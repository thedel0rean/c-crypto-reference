#include "blowfish.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    static const uint8_t key[8] = { 0 };
    static const uint8_t plaintext[8] = { 0 };
    static const uint8_t expected[8] = {
        0x4e,0xf9,0x97,0x45,0x61,0x98,0xdd,0x78
    };
    blowfish_ctx ctx;
    uint8_t encrypted[8];
    uint8_t decrypted[8];

    if (blowfish_init(&ctx, key, sizeof(key)) != 0) return 1;
    blowfish_encrypt_block(&ctx, plaintext, encrypted);
    blowfish_decrypt_block(&ctx, encrypted, decrypted);

    if (memcmp(encrypted, expected, 8) != 0 ||
        memcmp(decrypted, plaintext, 8) != 0) {
        fprintf(stderr, "Blowfish test failed\n");
        return 1;
    }
    puts("Blowfish tests passed");
    return 0;
}
