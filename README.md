# Reference Crypto in C

Small, readable implementations of classic cryptographic and encoding
algorithms. Each algorithm is deliberately self-contained: copy its file from
`src/` and its matching header from `include/` into another project without
bringing along the rest of this repository.

> **Warning**
>
> This code is for education, interoperability experiments, and comparison
> with algorithm specifications. It is **not hardened cryptographic code**.
> It does not provide side-channel resistance, secure key erasure, misuse-
> resistant modes, authenticated encryption, or production-grade validation.
> Several included algorithms are cryptographically broken or obsolete.
> Do not use this library to protect passwords, private data, network traffic,
> software updates, or anything else that needs real security. Use a maintained
> cryptographic library instead.

## Included algorithms

| Algorithm | Files | Interface |
| --- | --- | --- |
| AES-128/192/256 | `aes.c`, `aes.h` | Single 16-byte block |
| ARCFOUR (RC4-compatible) | `arcfour.c`, `arcfour.h` | Streaming bytes |
| Base64 | `base64.c`, `base64.h` | Encode and decode buffers |
| Blowfish | `blowfish.c`, `blowfish.h` | Single 8-byte block |
| DES | `des.c`, `des.h` | Single 8-byte block |
| MD2 | `md2.c`, `md2.h` | Incremental and one-shot hash |
| MD5 | `md5.c`, `md5.h` | Incremental and one-shot hash |
| ROT13 | `rot13.c`, `rot13.h` | Text transform |
| SHA-1 | `sha1.c`, `sha1.h` | Incremental and one-shot hash |
| SHA-256 | `sha256.c`, `sha256.h` | Incremental and one-shot hash |

Base64 and ROT13 are encodings, not encryption. ARCFOUR, DES, MD2, MD5, and
SHA-1 must be considered obsolete for security. The block cipher examples only
process one raw block; real applications require a carefully selected mode,
padding rules where applicable, unique nonces or IVs, and authentication.

## Compile one algorithm

No generated files or external libraries are required. A C99 compiler is
enough. For example, compile and run only SHA-256 and its test:

```sh
cc -std=c99 -Wall -Wextra -pedantic -Iinclude \
  src/sha256.c tests/test_sha256.c -o test_sha256
./test_sha256
```

To use the pair from one directory, copy `src/sha256.c` and
`include/sha256.h` together and compile:

```sh
cc -std=c99 -Wall -Wextra -pedantic sha256.c your_program.c -o your_program
```

The source includes its header as `"sha256.h"`, so either keep both files in
the same directory or add the header directory with `-I`.

Every test file is also a small usage example. Substitute any algorithm name
in the first command, such as `aes`, `base64`, `des`, or `md5`.

## Build all tests

The optional Makefile is only a convenience:

```sh
make test
```

Equivalent direct compiler commands work just as well. Test vectors come from
the algorithms' standards or commonly published reference vectors.

## Design notes

- Only C standard library headers are used.
- Fixed-width integer types come from C99 `<stdint.h>`.
- APIs use caller-owned buffers and do not allocate memory.
- Tables and round steps stay visible to make comparison with specifications
  straightforward.
- Cipher APIs intentionally stop at the primitive operation. They do not
  pretend that a raw block cipher is a complete secure encryption scheme.
