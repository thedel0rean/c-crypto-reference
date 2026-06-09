#ifndef REFCRYPTO_ROT13_H
#define REFCRYPTO_ROT13_H

#include <stddef.h>

void rot13_transform(const char *input, char *output, size_t length);
void rot13_in_place(char *text);

#endif
