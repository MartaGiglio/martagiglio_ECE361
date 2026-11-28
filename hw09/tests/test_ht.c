#include <stdio.h>
#include <stdlib.h>

#include "../ht.h"

static int tests_passed = 0;
static int tests_failed = 0;

#define CHECK(condition, message) do { \
    if (condition) { \
        printf("PASS: %s\n", message); \
        tests_passed++; \
    } else { \
        printf("FAIL: %s\n", message); \
        tests_failed++; \
    } \
} while (0)


void test_create(void)
{
    CHECK(ht_create(0) == NULL, "Create with zero buckets");

    ht_t *t = ht_create(10);

    CHECK(t != NULL, "Create empty hash table");
    CHECK(ht_size(t) == 0, "Empty table has size zero");
    CHECK(ht_longest_chain(t) == 0, "Empty table has longest chain zero");

    ht_destroy(t);
}


void test_add_count(void)
{
    ht_t *t = ht_create(10);

    ht_add(t, 5);
    ht_add(t, 5);
    ht_add(t, 5);

    CHECK(ht_count(t, 5) == 3, "Same key added three times");
    CHECK(ht_size(t) == 1, "One distinct key");

    ht_destroy(t);
}


void test_collisions(void)
{
    ht_t *t = ht_create(10);

    ht_add(t, 5);
    ht_add(t, 15);

    CHECK(ht_count(t, 5) == 1, "Collision key 5");
    CHECK(ht_count(t, 15) == 1, "Collision key 15");
    CHECK(ht_count(t, 25) == 0, "Key never added");
    CHECK(ht_longest_chain(t) == 2, "Two nodes in same bucket");

    ht_destroy(t);
}


void test_1_to_1000(void)
{
    ht_t *t = ht_create(1000);

    for (int i = 1; i <= 1000; i++) {
        ht_add(t, i);
    }

    int correct = 1;

    for (int i = 1; i <= 1000; i++) {
        if (ht_count(t, i) != 1) {
            correct = 0;
            break;
        }
    }

    CHECK(correct, "Keys 1 to 1000 counted once");
    CHECK(ht_size(t) == 1000, "1000 distinct keys");

    ht_destroy(t);
}


void test_longest_chains(void)
{
    ht_t *t;

    /* Row 1 */
    t = ht_create(10);

    for (int i = 1; i <= 1000; i++) {
        ht_add(t, i);
    }

    CHECK(ht_longest_chain(t) == 100, "Row 1: longest chain is 100");

    ht_destroy(t);

    /* Row 2 */
    t = ht_create(1000);

    for (int i = 1; i <= 1000; i++) {
        ht_add(t, i);
    }

    CHECK(ht_longest_chain(t) == 1, "Row 2: longest chain is 1");

    ht_destroy(t);

    /* Row 3 */
    t = ht_create(1000);

    for (int i = 1; i <= 1000; i++) {
        ht_add(t, i * 10);
    }

    CHECK(ht_longest_chain(t) == 10, "Row 3: longest chain is 10");

    ht_destroy(t);

    /* Row 4 */
    t = ht_create(1009);

    for (int i = 1; i <= 1000; i++) {
        ht_add(t, i * 10);
    }

    CHECK(ht_longest_chain(t) == 1, "Row 4: longest chain is 1");

    ht_destroy(t);
}


void test_null_arguments(void)
{
    CHECK(ht_add(NULL, 5) == -1, "Add with NULL");
    CHECK(ht_count(NULL, 5) == 0, "Count with NULL");
    CHECK(ht_size(NULL) == 0, "Size with NULL");
    CHECK(ht_longest_chain(NULL) == 0, "Longest chain with NULL");

    ht_destroy(NULL);

    CHECK(1, "Destroy with NULL");
}


int main(void)
{
    printf("\n===== HASH TABLE TESTS =====\n\n");

    test_create();
    test_add_count();
    test_collisions();
    test_1_to_1000();
    test_longest_chains();
    test_null_arguments();

    printf("\n===== RESULTS =====\n");
    printf("Passed: %d\n", tests_passed);
    printf("Failed: %d\n", tests_failed);

    return tests_failed == 0 ? EXIT_SUCCESS : EXIT_FAILURE;
}
