#include "des.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    static const uint8_t key[8] = {
        0x13,0x34,0x57,0x79,0x9b,0xbc,0xdf,0xf1
    };
    static const uint8_t plaintext[8] = {
        0x01,0x23,0x45,0x67,0x89,0xab,0xcd,0xef
    };
    static const uint8_t expected[8] = {
        0x85,0xe8,0x13,0x54,0x0f,0x0a,0xb4,0x05
    };
    des_ctx ctx;
    uint8_t encrypted[8];
    uint8_t decrypted[8];

    des_init(&ctx, key);
    des_encrypt_block(&ctx, plaintext, encrypted);
    des_decrypt_block(&ctx, encrypted, decrypted);

    if (memcmp(encrypted, expected, 8) != 0 ||
        memcmp(decrypted, plaintext, 8) != 0) {
        fprintf(stderr, "DES test failed\n");
        return 1;
    }
    puts("DES tests passed");
    return 0;
}
