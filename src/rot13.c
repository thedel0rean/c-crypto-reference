#include "rot13.h"

static char rot13_char(char c)
{
    if (c >= 'a' && c <= 'z') {
        return (char)('a' + (c - 'a' + 13) % 26);
    }
    if (c >= 'A' && c <= 'Z') {
        return (char)('A' + (c - 'A' + 13) % 26);
    }
    return c;
}

void rot13_transform(const char *input, char *output, size_t length)
{
    size_t i;
    for (i = 0; i < length; ++i) {
        output[i] = rot13_char(input[i]);
    }
}

void rot13_in_place(char *text)
{
    while (*text != '\0') {
        *text = rot13_char(*text);
        ++text;
    }
}
