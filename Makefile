CC ?= cc
CFLAGS ?= -std=c99 -Wall -Wextra -pedantic -O2
CPPFLAGS ?= -Iinclude

ALGORITHMS = aes arcfour base64 blowfish des md2 md5 rot13 sha1 sha256
TESTS = $(ALGORITHMS:%=build/test_%)

.PHONY: all test clean

all: $(TESTS)

build:
	mkdir -p build

build/test_%: src/%.c tests/test_%.c include/%.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $< tests/test_$*.c -o $@

test: all
	@set -e; for test_program in $(TESTS); do ./$$test_program; done

clean:
	rm -rf build
