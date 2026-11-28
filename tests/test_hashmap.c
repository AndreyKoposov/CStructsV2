#include <CUnit/Basic.h>

#include "structs/hashmap.h"
#include "utils/comparators.h"
#include "utils/hashs.h"


void test_hashmap_put(void) {
    // Arrange
    HashMap* map = hashmap(sizeof(int), sizeof(int), comparator_int, hash_int, NULL);
    int ak = 0;
    int av = 17;

    // Act
    mapput(map, &ak, &av);

    // Assert
    CU_ASSERT_EQUAL(mapsize(map), 1);

    // Clean up
    mapdes(map);
}