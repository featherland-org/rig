#pragma once

typedef unsigned long long stringhash_t;

typedef struct {
	unsigned length;
	struct {
		stringhash_t hash;
		const char *value;
	} entries[512];
} StringPool;

static inline stringhash_t hash_string(const char *str) {
    stringhash_t hash = 0xcbf29ce484222325ULL;
    while (*str) hash = (hash ^ *str++) * 0x100000001b3ULL;
    return hash;
}
