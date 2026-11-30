
#include <stdio.h>
#include <stdlib.h>
#include "../ht.h"

static int failures = 0;

static void check(int ok, const char *name)
{
    printf("%s: %s\n", ok ? "PASS" : "FAIL", name);
    if (!ok)
        failures++;
}

static ht_t *build(size_t nbuckets, int first, int step, int n)
{
    ht_t *t = ht_create(nbuckets);
    if (t == NULL)
        return NULL;
    for (int k = 0; k < n; k++) {
        if (ht_add(t, first + k * step) != 0) {
            ht_destroy(t);
            return NULL;
        }
    }
    return t;
}

static void test_zero_buckets(void)
{
    ht_t *t = ht_create(0);
    check(t == NULL, "0 buckets gives NULL");
    ht_destroy(t);
}

static void test_empty_table(void)
{
    ht_t *t = ht_create(10);
    check(t != NULL, "empty table: create succeeds");
    check(ht_size(t) == 0, "empty table: size 0");
    check(ht_longest_chain(t) == 0, "empty table: longest chain 0");
    check(ht_count(t, 0) == 0 && ht_count(t, 7) == 0,
          "empty table: any key counted 0");
    ht_destroy(t);
}

static void test_one_key_three_times(void)
{
    ht_t *t = ht_create(10);
    int ok = ht_add(t, 7) == 0 && ht_add(t, 7) == 0 && ht_add(t, 7) == 0;
    check(ok, "one key x3: each add returns 0");
    check(ht_count(t, 7) == 3, "one key x3: count 3");
    check(ht_size(t) == 1, "one key x3: size 1");
    check(ht_longest_chain(t) == 1, "one key x3: longest chain 1");
    ht_destroy(t);
}

static void test_same_bucket(void)
{
    ht_t *t = ht_create(10);
    ht_add(t, 5);
    ht_add(t, 15);
    check(ht_count(t, 5) == 1, "same bucket: 5 counted 1");
    check(ht_count(t, 15) == 1, "same bucket: 15 counted 1");
    check(ht_count(t, 25) == 0, "same bucket: 25 (never added) counted 0");
    check(ht_size(t) == 2, "same bucket: size 2");
    check(ht_longest_chain(t) == 2, "same bucket: longest chain 2");
    ht_destroy(t);
}

static void test_one_to_thousand(void)
{
    ht_t *t = build(10, 1, 1, 1000);
    check(t != NULL, "1..1000: all adds succeed");

    int all_once = 1;
    for (int k = 1; k <= 1000; k++) {
        if (ht_count(t, k) != 1) {
            all_once = 0;
            printf("    key %d counted %zu, expected 1\n", k, ht_count(t, k));
            break;
        }
    }
    check(all_once, "1..1000: each key counted once");
    check(ht_size(t) == 1000, "1..1000: size 1000");
    check(ht_count(t, 0) == 0 && ht_count(t, 1001) == 0,
          "1..1000: keys outside range counted 0");
    ht_destroy(t);
}

static void table2_row(const char *name, size_t nbuckets,
                       int first, int step, int n, size_t expected)
{
    ht_t *t = build(nbuckets, first, step, n);
    size_t got = ht_longest_chain(t);
    if (got != expected)
        printf("    longest chain %zu, expected %zu\n", got, expected);
    check(t != NULL && got == expected, name);
    ht_destroy(t);
}

static void test_table2(void)
{
    table2_row("Table 2 row 1: 1..1000, 10 buckets -> 100",
               10, 1, 1, 1000, 100);
    table2_row("Table 2 row 2: 1..1000, 1000 buckets -> 1",
               1000, 1, 1, 1000, 1);
    table2_row("Table 2 row 3: 10..10000 by 10, 1000 buckets -> 10",
               1000, 10, 10, 1000, 10);
    table2_row("Table 2 row 4: 10..10000 by 10, 1009 buckets -> 1",
               1009, 10, 10, 1000, 1);
}

static void test_null_arguments(void)
{
    check(ht_add(NULL, 5) == -1, "NULL: add returns -1");
    check(ht_count(NULL, 5) == 0, "NULL: count 0");
    check(ht_size(NULL) == 0, "NULL: size 0");
    check(ht_longest_chain(NULL) == 0, "NULL: longest chain 0");
    ht_destroy(NULL);
    check(1, "NULL: destroy does nothing");
}

static void test_destroy_full(void)
{
    ht_t *a = build(1, 0, 1, 500);
    ht_t *b = build(7, 0, 1, 500);
    ht_t *c = build(10, 3, 0, 50);
    check(a != NULL && b != NULL && c != NULL, "destroy full: tables built");
    check(ht_longest_chain(a) == 500, "destroy full: 1 bucket chain is 500");
    check(ht_count(c, 3) == 50 && ht_size(c) == 1,
          "destroy full: repeated key count 50, size 1");
    ht_destroy(a);
    ht_destroy(b);
    ht_destroy(c);
    check(1, "destroy full: three full tables destroyed");
}

int main(void)
{
    test_zero_buckets();
    test_empty_table();
    test_one_key_three_times();
    test_same_bucket();
    test_one_to_thousand();
    test_table2();
    test_null_arguments();
    test_destroy_full();

    if (failures == 0)
        printf("\nAll tests passed.\n");
    else
        printf("\n%d test(s) FAILED.\n", failures);
    return failures == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
