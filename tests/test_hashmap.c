#include <CUnit/Basic.h>

#include "structs/hashmap.h"
#include "utils/comparators.h"
#include "utils/hashs.h"


void test_hashmap_put(void) {
    // Arrange
    HashMap* map = hashmap(sizeof(int), sizeof(int), comparator_int, hash_int, NULL);
    int ak = 0;
    int av = 17;
    int bk = 1;
    int bv = 17;
    int ck = 0;
    int cv = 17;

    // Act
    int status1 = mapput(map, &ak, &av);
    int status2 = mapput(map, &bk, &bv);
    int status3 = mapput(map, &ck, &cv);

    // Assert
    CU_ASSERT_EQUAL(status1, 0);
    CU_ASSERT_EQUAL(status2, 0);
    CU_ASSERT_EQUAL(status3, 0);

    CU_ASSERT_EQUAL(mapsize(map), 2);

    // Clean up
    mapdes(map);
}

void test_hashmap_get(void) {
    // Arrange
    HashMap* map = hashmap(sizeof(int), sizeof(int), comparator_int, hash_int, NULL);
    int ak = 0;
    int av = 17;
    int bk = 1;
    int bv = 15;
    int ck = 2;
    int cv = 17;

    mapput(map, &ak, &av);
    mapput(map, &bk, &bv);
    mapput(map, &ck, &cv);

    // Act
    int _bv;
    int status = mapget(map, &bk, &_bv);

    // Assert
    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(mapsize(map), 3);
    CU_ASSERT_EQUAL(_bv, bv);

    // Clean up
    mapdes(map);
}

void test_hashmap_delete(void) {
    // Arrange
    HashMap* map = hashmap(sizeof(int), sizeof(int), comparator_int, hash_int, NULL);
    int ak = 0;
    int av = 17;
    int bk = 1;
    int bv = 15;
    int ck = 2;
    int cv = 17;

    mapput(map, &ak, &av);
    mapput(map, &bk, &bv);
    mapput(map, &ck, &cv);

    // Act
    int status = mapdel(map, &ck);

    // Assert
    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(mapsize(map), 2);
    CU_ASSERT_EQUAL(mapget(map, &ck, &cv), -1);

    // Clean up
    mapdes(map);
}