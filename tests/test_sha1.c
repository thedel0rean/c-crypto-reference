#include "sha1.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    static const uint8_t expected[20] = {
        0xa9,0x99,0x3e,0x36,0x47,0x06,0x81,0x6a,0xba,0x3e,
        0x25,0x71,0x78,0x50,0xc2,0x6c,0x9c,0xd0,0xd8,0x9d
    };
    uint8_t digest[SHA1_DIGEST_SIZE];

    sha1((const uint8_t *)"abc", 3, digest);
    if (memcmp(digest, expected, sizeof(expected)) != 0) {
        fprintf(stderr, "SHA-1 test failed\n");
        return 1;
    }
    puts("SHA-1 tests passed");
    return 0;
}
