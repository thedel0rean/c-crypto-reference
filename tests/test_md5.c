#include "md5.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    static const uint8_t expected[16] = {
        0x90,0x01,0x50,0x98,0x3c,0xd2,0x4f,0xb0,
        0xd6,0x96,0x3f,0x7d,0x28,0xe1,0x7f,0x72
    };
    md5_ctx ctx;
    uint8_t digest[MD5_DIGEST_SIZE];

    /* Incremental use is equivalent to the one-shot md5() helper. */
    md5_init(&ctx);
    md5_update(&ctx, (const uint8_t *)"a", 1);
    md5_update(&ctx, (const uint8_t *)"bc", 2);
    md5_final(&ctx, digest);

    if (memcmp(digest, expected, sizeof(expected)) != 0) {
        fprintf(stderr, "MD5 test failed\n");
        return 1;
    }
    puts("MD5 tests passed");
    return 0;
}
