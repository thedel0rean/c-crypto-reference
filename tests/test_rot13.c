#include "rot13.h"

#include <stdio.h>
#include <string.h>

int main(void)
{
    const char input[] = "Hello, World!";
    const char expected[] = "Uryyb, Jbeyq!";
    char output[sizeof(input)];

    rot13_transform(input, output, sizeof(input));
    if (strcmp(output, expected) != 0) {
        fprintf(stderr, "ROT13 transform test failed\n");
        return 1;
    }
    rot13_in_place(output);
    if (strcmp(output, input) != 0) {
        fprintf(stderr, "ROT13 inverse test failed\n");
        return 1;
    }
    puts("ROT13 tests passed");
    return 0;
}
