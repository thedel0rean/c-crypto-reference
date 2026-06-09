#include "md2.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    static const uint8_t expected[16] = {
        0xda,0x85,0x3b,0x0d,0x3f,0x88,0xd9,0x9b,
        0x30,0x28,0x3a,0x69,0xe6,0xde,0xd6,0xbb
    };
    uint8_t digest[MD2_DIGEST_SIZE];

    md2((const uint8_t *)"abc", 3, digest);
    if (memcmp(digest, expected, sizeof(expected)) != 0) {
        fprintf(stderr, "MD2 test failed\n");
        return 1;
    }
    puts("MD2 tests passed");
    return 0;
}
