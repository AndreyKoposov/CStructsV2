#ifndef HASH_H
#define HASH_H

#include <stddef.h>


typedef size_t (*hash)(void* d, void* ctx);

size_t hash_int(void* data, void* ctx);
size_t hash_double(void* data, void* ctx);
size_t hash_char(void* data, void* ctx);
size_t hash_string(void* data, void* ctx);


#endif