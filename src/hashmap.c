#include <stdlib.h>
#include <string.h>
#include <stdio.h>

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

typedef struct _frame {
    HashMap* map;
    void* key;
    void* value;
    bool found;
    size_t counter;
    size_t index;
} _Frame;

size_t _index(HashMap* map, void* key) {
    return map->gethash(key, map->ctx) % vecsize(map->buckets);
}

bool _equals(HashMap* map, void* d1, void* d2) {
    return map->comp(d1, d2, map->ctx) == 0;
}

void _free_pair(void* data, void* ctx) {
    (void)ctx;
    free(*(void**)data);
}

void _put(void* data, void* ctx) {
    void* pair = *(void**)data;
    _Frame* frame = ctx;

    if (_equals(frame->map, pair, frame->key) && !frame->found) {
        memcpy((char*)pair + frame->map->key_size, (char*)frame->value, frame->map->val_size);
        frame->found = true;
    }
}

void _get(void* data, void* ctx) {
    void* pair = *(void**)data;
    _Frame* frame = ctx;

    if (_equals(frame->map, pair, frame->key) && !frame->found) {
        memcpy((char*)frame->value, (char*)pair + frame->map->key_size, frame->map->val_size);
        frame->found = true;
    }
}

void _del(void* data, void* ctx) {
    void* pair = *(void**)data;
    _Frame* frame = ctx;

    if (_equals(frame->map, pair, frame->key)) {
        frame->index = frame->counter;
        frame->value = pair;
        frame->found = true;
    }
    frame->counter++;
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
    List* bucket = NULL;
    if (vecget(map->buckets, index, &bucket) == -1) return -1;
    if (!bucket) return -1;

    _Frame frame = {map, key, data, false, 0, 0};
    listfor(bucket, _put, &frame);
    if (frame.found)
        return 0;

    char* bytes = malloc(map->key_size + map->val_size);
    if (!bytes) return -1;
    memcpy(bytes, key, map->key_size);
    memcpy(bytes+map->key_size, data, map->val_size);

    int status = listpushb(bucket, &bytes);
    if (status == -1) return -1;
    map->size++;

    return 0;
}

int mapget(HashMap* map, void* key, void* out) {
    if (!map || !key || !out) return -1;

    size_t index = _index(map, key);
    List* bucket = NULL;
    if (vecget(map->buckets, index, &bucket) == -1) return -1;
    if (!bucket) return -1;

    _Frame frame = {map, key, out, false, 0, 0};
    listfor(bucket, _get, &frame);
    if (frame.found)
        return 0;
    else
        return -1;
}

int mapdel(HashMap* map, void* key) {
    if (!map || !key) return -1;

    size_t index = _index(map, key);
    List* bucket = NULL;
    if (vecget(map->buckets, index, &bucket) == -1) return -1;
    if (!bucket) return -1;

    _Frame frame = {map, key, NULL, false, 0, 0};
    listfor(bucket, _del, &frame);
    if (!frame.found)
        return -1;

    int status = listerase(bucket, frame.index);
    if (status == 0) {
        free(frame.value);
        map->size--;
        return 0;
    }

    return -1;
}

int mapfor(HashMap* map, void (*fn)(void*, void*), void* ctx) {
    if (!map || !fn) return -1;

    for (size_t i = 0; i < vecsize(map->buckets); i++) {
        List* bucket;
        if (vecget(map->buckets, i, &bucket) == -1) return -1;

        for (size_t j = 0; j < listsize(bucket); j++) {
            void** data = listat(bucket, j);
            fn((char*)(*data) + map->key_size, ctx);
        }
    }

    return 0;
}