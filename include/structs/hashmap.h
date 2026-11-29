#ifndef HASHMAP_H
#define HASHMAP_H

#include "utils/comparators.h"
#include "utils/hashs.h"


typedef struct hashmap HashMap;


HashMap* hashmap(size_t key_size, size_t val_size, comparator comp, hash gethash, void* ctx);
void mapdes(HashMap* map);
int mapput(HashMap* map, void* key, void* data);
int mapget(HashMap* map, void* key, void* out);
int mapdel(HashMap* map, void* key);
int mapfor(HashMap* map, void (*fn)(void*, void*), void* ctx);
size_t mapsize(HashMap* map);


#endif
