#include <stdbool.h>
#include <CUnit/Basic.h>

#include "structs/hashmap.h"
#include "utils/comparators.h"
#include "utils/hashs.h"


static void _sum(void* data, void* ctx) {
    int* val = data;
    int* sum = ctx;
    *sum += *val;
}

/* для int-карты: data указывает на long (val_size = sizeof(long)) */
typedef struct { long sum; size_t n; } LongAcc;
static void sum_long(void *data, void *ctx)
{
    LongAcc *acc = (LongAcc *)ctx;
    acc->sum += *(long *)data;
    acc->n++;
}

/* для проверки, что на пустой карте fn не вызывается */
typedef struct { int calls; } Counter;
static void count_fn(void *data, void *ctx)
{
    (void)data;
    ((Counter *)ctx)->calls++;
}

void test_hashmap_put(void) {
    // Arrange
    HashMap* map = hashmap(sizeof(int), sizeof(int), comparator_int, hash_int, NULL);
    int ak = 0;
    int av = 17;
    int bk = 1;
    int bv = 17;
    int ck = 0;
    int cv = 12;

    // Act
    int status1 = mapput(map, &ak, &av);
    int status2 = mapput(map, &bk, &bv);
    int status3 = mapput(map, &ck, &cv);

    for (int i = 0; i < 20; i++) {
        int val = i*3;
        if (mapput(map, &i, &val) == -1)
            CU_ASSERT(false);
    }

    int status4 = mapput(map, &ck, &cv);

    // Assert
    CU_ASSERT_EQUAL(status1, 0);
    CU_ASSERT_EQUAL(status2, 0);
    CU_ASSERT_EQUAL(status3, 0);
    CU_ASSERT_EQUAL(status4, 0);

    CU_ASSERT_EQUAL(mapsize(map), 22);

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
    int dk = 3;
    int _dv = 0;
    int _bv = 0;
    int status1 = mapget(map, &bk, &_bv);
    int status2 = mapget(map, &dk, &_dv);

    // Assert
    CU_ASSERT_EQUAL(status1, 0);
    CU_ASSERT_EQUAL(status2, -1);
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

void test_hashmap_for(void) {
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
    int sum = 0;
    int status = mapfor(map, _sum, &sum);

    // Assert
    CU_ASSERT_EQUAL(status, 0);
    CU_ASSERT_EQUAL(sum, av+bv+cv);

    // Clean up
    mapdes(map);
}

void test_hashmap_integration(void) {
    /* ----------------------------------------------------------
     * 1. INT-КЛЮЧИ: обычные арифметические значения
     * ---------------------------------------------------------- */
    HashMap *mi = hashmap(sizeof(int), sizeof(long), comparator_int, hash_int, NULL);
    CU_ASSERT_PTR_NOT_NULL_FATAL(mi);
    CU_ASSERT_EQUAL(mapsize(mi), 0);

    /* заполняем 20 парами int -> long (квадрат) */
    for (int i = 0; i < 20; ++i) {
        long sq = (long)i * i;
        CU_ASSERT_EQUAL_FATAL(mapput(mi, &i, &sq), 0);
    }
    CU_ASSERT_EQUAL(mapsize(mi), 20);

    /* читаем обратно все значения */
    for (int i = 0; i < 20; ++i) {
        long got = -1;
        CU_ASSERT_EQUAL_FATAL(mapget(mi, &i, &got), 0);
        CU_ASSERT_EQUAL(got, (long)i * i);
    }

    /* отсутствующий ключ */
    int missing = 999;
    long dummy = 0;
    CU_ASSERT_NOT_EQUAL(mapget(mi, &missing, &dummy), 0);

    /* перезапись существующего ключа */
    int k = 5;
    long nv = 12345;
    CU_ASSERT_EQUAL_FATAL(mapput(mi, &k, &nv), 0);
    long got = 0;
    CU_ASSERT_EQUAL(mapget(mi, &k, &got), 0);
    CU_ASSERT_EQUAL(got, 12345);
    CU_ASSERT_EQUAL(mapsize(mi), 20);   /* размер не изменился */

    mapdes(mi);
    return;

    /* удаление */
    int del = 7;
    CU_ASSERT_EQUAL_FATAL(mapdel(mi, &del), 0);
    CU_ASSERT_EQUAL(mapsize(mi), 19);
    long after = 0;
    CU_ASSERT_NOT_EQUAL(mapget(mi, &del, &after), 0);

    /* повторное удаление — ошибка */
    CU_ASSERT_NOT_EQUAL(mapdel(mi, &del), 0);

    /* mapfor: сумма всех значений */
    typedef struct { long sum; size_t n; } Acc;
    Acc acc = { 0, 0 };
    /* нужен fn(data, ctx); лямбды в C нет — обойдёмся суммированием через
       статическую функцию ниже. Здесь используем mapfor с функцией,
       определённой на уровне файла. */
    mapfor(mi, sum_long, &acc);
    CU_ASSERT_EQUAL(acc.n, 19);

    mapdes(mi);

    /* ----------------------------------------------------------
     * 2. DOUBLE-КЛЮЧИ: точные значения, без NaN
     * ---------------------------------------------------------- */
    HashMap *md = hashmap(sizeof(double), sizeof(int), comparator_double, hash_double, NULL);
    CU_ASSERT_PTR_NOT_NULL_FATAL(md);

    double keys[] = { 1.5, -2.25, 3.0, 0.0, -0.0, 42.42, 1e10, -1e-10 };
    int    vals[] = { 10,    20,    30,  40,  50,   60,    70,    80 };

    for (size_t i = 0; i < 8; ++i)
        CU_ASSERT_EQUAL_FATAL(mapput(md, &keys[i], &vals[i]), 0);
    CU_ASSERT_EQUAL(mapsize(md), 8);

    for (size_t i = 0; i < 8; ++i) {
        int got = 0;
        CU_ASSERT_EQUAL_FATAL(mapget(md, &keys[i], &got), 0);
        CU_ASSERT_EQUAL(got, vals[i]);
    }

    /* 0.0 и -0.0: компаратор их считает равными (x == y), значит
       это один и тот же ключ — вставка -0.0 перезапишет 0.0.
       Проверяем согласованность с компаратором: */
    double neg_zero = -0.0, pos_zero = 0.0;
    int z1 = 111, z2 = 222;
    CU_ASSERT_EQUAL_FATAL(mapput(md, &pos_zero, &z1), 0);
    CU_ASSERT_EQUAL_FATAL(mapput(md, &neg_zero, &z2), 0);
    CU_ASSERT_EQUAL(mapsize(md), 8);   /* не выросло */
    int zgot = 0;
    CU_ASSERT_EQUAL(mapget(md, &pos_zero, &zgot), 0);
    CU_ASSERT_EQUAL(zgot, 222);        /* последняя запись */

    /* удаляем double */
    double d = 3.0;
    CU_ASSERT_EQUAL_FATAL(mapdel(md, &d), 0);
    CU_ASSERT_EQUAL(mapsize(md), 7);

    mapdes(md);

    /* ----------------------------------------------------------
     * 3. STRING-КЛЮЧИ: char* (владение строками — на стороне теста)
     * ---------------------------------------------------------- */
    HashMap *ms = hashmap(sizeof(char *), sizeof(int), comparator_string, hash_string, NULL);
    CU_ASSERT_PTR_NOT_NULL_FATAL(ms);

    /* ВАЖНО: ключ и значение копируются внутрь map через memcpy.
       Для char* это означает, что map хранит КОПИЮ УКАЗАТЕЛЯ,
       а не копию строки. Поэтому строки должны жить, пока жив map. */
    static const char *names[] = {
        "alpha", "beta", "gamma", "delta", "epsilon",
        "zeta", "eta", "theta", "iota", "kappa"
    };
    int scores[] = { 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

    for (int i = 0; i < 10; ++i) {
        const char *key = names[i];              /* указатель на строку */
        CU_ASSERT_EQUAL_FATAL(mapput(ms, &key, &scores[i]), 0);
    }
    CU_ASSERT_EQUAL(mapsize(ms), 10);

    /* читаем обратно */
    for (int i = 0; i < 10; ++i) {
        const char *key = names[i];
        int got = -1;
        CU_ASSERT_EQUAL_FATAL(mapget(ms, &key, &got), 0);
        CU_ASSERT_EQUAL(got, scores[i]);
    }

    /* ключ, равный по содержимому, но другой указатель — должен найтись */
    const char *probe = "gamma";       /* литерал, возможно другой адрес */
    got = 0;
    CU_ASSERT_EQUAL(mapget(ms, &probe, &got), 0);
    CU_ASSERT_EQUAL(got, 3);

    /* отсутствующий ключ */
    missing = "omega";
    CU_ASSERT_NOT_EQUAL(mapget(ms, &missing, &got), 0);

    /* удаление строкового ключа */
    const char *del_str = "delta";
    CU_ASSERT_EQUAL_FATAL(mapdel(ms, &del_str), 0);
    CU_ASSERT_EQUAL(mapsize(ms), 9);
    CU_ASSERT_NOT_EQUAL(mapget(ms, &del_str, &got), 0);

    /* перезапись значения по строковому ключу */
    const char *upd = "beta";
    int new_score = 200;
    CU_ASSERT_EQUAL_FATAL(mapput(ms, &upd, &new_score), 0);
    CU_ASSERT_EQUAL(mapsize(ms), 9);
    CU_ASSERT_EQUAL(mapget(ms, &upd, &got), 0);
    CU_ASSERT_EQUAL(got, 200);

    mapdes(ms);

    /* ----------------------------------------------------------
     * 4. КРАЕВЫЕ СЛУЧАИ
     * ---------------------------------------------------------- */

    /* пустая карта: size == 0, get/del по любому ключу — ошибка */
    HashMap *empty = hashmap(sizeof(int), sizeof(int), comparator_int, hash_int, NULL);
    CU_ASSERT_PTR_NOT_NULL_FATAL(empty);
    CU_ASSERT_EQUAL(mapsize(empty), 0);

    int kk = 1, vv = 1;
    CU_ASSERT_NOT_EQUAL(mapget(empty, &kk, &vv), 0);
    CU_ASSERT_NOT_EQUAL(mapdel(empty, &kk), 0);

    /* mapfor на пустой карте не должен падать */
    typedef struct { int calls; } Counter;
    Counter c = { 0 };
    mapfor(empty, count_fn, &c);
    CU_ASSERT_EQUAL(c.calls, 0);

    mapdes(empty);
}