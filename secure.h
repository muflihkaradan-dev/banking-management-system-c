#ifndef SECURE_H
#define SECURE_H

#include <stddef.h>
#include <stdint.h>

#define SALT_SIZE 16
#define HASH_SIZE 32
#define HASH_HEX_SIZE (HASH_SIZE * 2 + 1)

// Generate a random salt (SALT_SIZE-1 characters + '\0')
void generate_salt(char *salt, size_t size);

// Hash password+salt → hex string
void hash_password(const char *password, const char *salt, char *outHex);

// Verify if given password matches stored hash
int verify_password(const char *password, const char *salt, const char *storedHash);

// SHA-256 wrapper (non-static so usable inside secure.c and optionally other files)
void sha256(const uint8_t *data, size_t len, uint8_t outHash[HASH_SIZE]);

#endif
