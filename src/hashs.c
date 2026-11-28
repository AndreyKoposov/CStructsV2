#include <stdint.h>
#include <string.h>

#include "utils/hashs.h"


size_t hash_int(void* data, void* ctx) {
    (void)ctx;
    uint64_t* key = data;
    uint64_t x = (uint64_t)(*key);
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;

    return (size_t)x;
}

size_t hash_double(void* data, void* ctx) {
    (void)ctx;
    double* key = data;
    if (*key == 0.0) *key = 0.0;
    uint64_t bits;
    memcpy(&bits, key, sizeof(bits));
    bits ^= bits >> 33;
    bits *= 0xff51afd7ed558ccdULL;
    bits ^= bits >> 33;
    bits *= 0xc4ceb9fe1a85ec53ULL;
    bits ^= bits >> 33;

    return (size_t)bits;
}

size_t hash_char(void* data, void* ctx) {
    (void)ctx;
    char* key = data;
    uint32_t x = (uint32_t)(unsigned char)(*key);
    x *= 2654435761u;
    x ^= x >> 16;

    return (size_t)x;
}

size_t hash_string(void* data, void* ctx) {
    (void)ctx;
    const char* key = data;
    uint64_t h = 1469598103934665603ULL;
    const unsigned char *p = (const unsigned char *)key;
    while (*p) {
        h ^= *p++;
        h *= 1099511628211ULL;
    }
    return (size_t)h;
}