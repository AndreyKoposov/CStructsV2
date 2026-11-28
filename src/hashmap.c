#include <stdlib.h>
#include <string.h>

#include "structs/hashmap.h"
#include "structs/vector.h"
#include "structs/list.h"
#include "utils/comparators.h"
#include "utils/hashs.h"

#define BUCKETS_INIT 16


typedef struct hnode {
    void* data;
} HNode;

typedef struct hashmap {
    Vector* buckets;
    size_t size;
    size_t key_size;
    size_t val_size;
    comparator comp;
    hash gethash;
    void* ctx;
} HashMap;

typedef struct _map_key {
    HashMap* map;
    void* key;
    void* value;
} _MK;

size_t _index(HashMap* map, void* key) {
    return map->gethash(key, map->ctx) & (vecsize(map->buckets)-1);
}

bool _equals(HashMap* map, void* d1, void* d2) {
    return map->comp(d1, d2, map->ctx) == 0;
}

void _free_pair(void* data, void* ctx) {
    (void)ctx;
    free(*(void**)data);
}

void _search(void* data, void* ctx) {
    void* pair = *(void**)data;
    _MK* map_key = ctx;

    HashMap* map = map_key->map;
    void* key = map_key->key;

    if (_equals(map, pair, key))
        memcpy((char*)map_key->value, (char*)pair+map->key_size, map->val_size);
}


size_t mapsize(HashMap* map) { return map->size; }

HashMap* hashmap(size_t key_size, size_t val_size, comparator comp, hash gethash, void* ctx) {
    if (!comp || !gethash || val_size == 0 || key_size == 0) return NULL;

    HashMap* map = malloc(sizeof(HashMap));
    if (!map) return NULL;

    Vector* buckets = vector(sizeof(List*), NULL, NULL);
    if (!buckets) {
        free(map);
        return NULL;
    }

    for (size_t i = 0; i < BUCKETS_INIT; i++) {
        List* bucket = list(sizeof(void*), NULL, NULL);
        vecpush(buckets, &bucket);
    }

    map->buckets = buckets;
    map->size = 0;
    map->key_size = key_size;
    map->val_size = val_size;
    map->comp = comp;
    map->gethash = gethash;
    map->ctx = ctx;

    return map;
}

void mapdes(HashMap* map) {
    if (!map) return;

    for (size_t i = 0; i < vecsize(map->buckets); i++) {
        List** bucket = vecat(map->buckets, i);
        listfor((*bucket), _free_pair, NULL);
        listdes(*bucket);
    }
    vecdes(map->buckets);
    free(map);

    return;
}

int mapput(HashMap* map, void* key, void* data) {
    if (!map || !key || !data) return -1;

    size_t index = _index(map, key);
    List* bucket;
    if (vecget(map->buckets, index, &bucket) == -1) return -1;

    for (size_t i = 0; i < listsize(bucket); i++) {
        void* node;
        listget(bucket, i, &node);

        if (_equals(map, node, key)) {
            memcpy((char*)node+map->key_size, (char*)data, map->val_size);
            return 0;
        }
    }

    char* bytes = malloc(map->key_size + map->val_size);
    if (!bytes) return -1;
    memcpy(bytes, key, map->key_size);
    memcpy(bytes+map->key_size, data, map->val_size);

    int status = listpushb(bucket, &bytes);
    map->size++;

    return status;
}

int mapget(HashMap* map, void* key, void* out) {
    if (!map || !key) return -1;

    size_t index = _index(map, key);
    List* bucket;
    if (vecget(map->buckets, index, &bucket) == -1) return -1;

    for (size_t i = 0; i < listsize(bucket); i++) {
        void* node;
        listget(bucket, i, &node);

        if (_equals(map, node, key)) {
            memcpy((char*)out, (char*)node+map->key_size, map->val_size);
            return 0;
        }
    }

    return -1;
}

int mapdel(HashMap* map, void* key) {
    if (!map || !key) return -1;

    size_t index = _index(map, key);
    List* bucket;
    if (vecget(map->buckets, index, &bucket) == -1) return -1;

    for (size_t i = 0; i < listsize(bucket); i++) {
        void* node;
        listget(bucket, i, &node);

        if (_equals(map, node, key)) {
            int status = listerase(bucket, i);
            free(node);
            if (status == 0)
                map->size--;
            return status;
        }
    }

    return -1;
}