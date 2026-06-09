#include "base64.h"

#include <stdio.h>
#include <string.h>

static int check(const char *plain, const char *encoded)
{
    char encoded_output[64];
    uint8_t decoded_output[64];
    size_t encoded_len;
    size_t decoded_len;
    size_t plain_len = strlen(plain);

    if (base64_encode((const uint8_t *)plain, plain_len,
                      encoded_output, sizeof(encoded_output),
                      &encoded_len) != 0 ||
        strcmp(encoded_output, encoded) != 0 ||
        encoded_len != strlen(encoded)) {
        return 0;
    }
    if (base64_decode(encoded, strlen(encoded), decoded_output,
                      sizeof(decoded_output), &decoded_len) != 0 ||
        decoded_len != plain_len ||
        memcmp(decoded_output, plain, plain_len) != 0) {
        return 0;
    }
    return 1;
}

int main(void)
{
    if (!check("", "") ||
        !check("f", "Zg==") ||
        !check("fo", "Zm8=") ||
        !check("foo", "Zm9v") ||
        !check("foobar", "Zm9vYmFy")) {
        fprintf(stderr, "Base64 test failed\n");
        return 1;
    }
    puts("Base64 tests passed");
    return 0;
}
