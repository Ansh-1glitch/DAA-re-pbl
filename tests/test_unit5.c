// ==============================================================
//   test_unit5.c — SCAE Unit Tests: Hashing & String Matching
//   Tests for: Hash Chaining, Hash Open Addressing,
//              Naive Match, KMP Search, Rabin-Karp Search
// ==============================================================

#include "../scae.h"
#include <assert.h>

#define PASS(name) printf("[PASS] %s\n", name)

extern void run_np_tests(void);

// ==============================================================
//   HASH CHAINING TESTS
// ==============================================================

void test_hash_chain() {
    // 1. Basic build: keys={10,20,30,40}, table_size=7
    //    10%7=3, 20%7=6, 30%7=2, 40%7=5 — no collisions!
    int keys1[] = {10, 20, 30, 40};
    AlgoResult r1 = hash_chain_build(keys1, 4, 7);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 4 * 7); // table_size * n
    assert(r1.steps == 0);          // 0 collisions for these keys
    // Bucket 6 should have key 20 at chain pos 0: output[6*4 + 0] = 20
    assert(r1.output[6 * 4 + 0] == 20);
    // Bucket 3 should have key 10
    assert(r1.output[3 * 4 + 0] == 10);
    free_result(&r1);
    PASS("hash_chain_build: 4 keys, no collisions");

    // 2. Collision test: keys={7,14} with table_size=7
    //    7%7=0, 14%7=0 → both land in bucket 0 → 1 collision
    int keys2[] = {7, 14};
    AlgoResult r2 = hash_chain_build(keys2, 2, 7);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.steps == 1); // 1 collision
    assert(r2.output[0 * 2 + 0] == 7);  // bucket 0, chain pos 0
    assert(r2.output[0 * 2 + 1] == 14); // bucket 0, chain pos 1
    free_result(&r2);
    PASS("hash_chain_build: collision detected");

    // 3. n=0 invalid
    AlgoResult r3 = hash_chain_build(keys1, 0, 7);
    assert(strcmp(r3.status, "INVALID_INPUT") == 0);
    free_result(&r3);
    PASS("hash_chain_build: n=0 invalid input");
}

void test_hash_chain_search() {
    int keys[] = {10, 20, 30, 40};

    // 1. Search for 20 — should be FOUND in bucket 6 (20%7=6)
    AlgoResult r1 = hash_chain_search(keys, 4, 7, 20);
    assert(strcmp(r1.status, "FOUND") == 0);
    assert(r1.output[0] == 6); // bucket 6
    assert(r1.output[1] == 0); // chain position 0
    assert(r1.steps > 0);
    free_result(&r1);
    PASS("hash_chain_search: key found");

    // 2. Search for 99 — NOT_FOUND
    AlgoResult r2 = hash_chain_search(keys, 4, 7, 99);
    assert(strcmp(r2.status, "NOT_FOUND") == 0);
    assert(r2.output[0] == -1);
    free_result(&r2);
    PASS("hash_chain_search: key not found");
}

// ==============================================================
//   HASH OPEN ADDRESSING TESTS
// ==============================================================

void test_hash_open() {
    // 1. keys={5,15,25}, table_size=10
    //    5%10=5 → slot 5
    //    15%10=5 → slot 5 taken → probe → slot 6
    //    25%10=5 → probe 5,6 taken → slot 7
    int keys1[] = {5, 15, 25};
    AlgoResult r1 = hash_open_build(keys1, 3, 10);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 10);
    assert(r1.output[5] == 5);  // 5 lands at slot 5
    assert(r1.output[6] == 15); // 15 probed to slot 6
    assert(r1.output[7] == 25); // 25 probed to slot 7
    assert(r1.steps > 0);       // some probes happened
    free_result(&r1);
    PASS("hash_open_build: linear probing works");

    // 2. n > table_size → TABLE_OVERFLOW
    int keys2[] = {1, 2, 3, 4, 5};
    AlgoResult r2 = hash_open_build(keys2, 5, 3);
    assert(strcmp(r2.status, "TABLE_OVERFLOW") == 0);
    free_result(&r2);
    PASS("hash_open_build: TABLE_OVERFLOW");

    // 3. n=0 invalid
    AlgoResult r3 = hash_open_build(keys1, 0, 10);
    assert(strcmp(r3.status, "INVALID_INPUT") == 0);
    free_result(&r3);
    PASS("hash_open_build: n=0 invalid input");
}

void test_hash_open_search() {
    int keys[] = {5, 15, 25};

    // 1. Search for 15 — at slot 6 (probed from 5%10=5)
    AlgoResult r1 = hash_open_search(keys, 3, 10, 15);
    assert(strcmp(r1.status, "FOUND") == 0);
    assert(r1.output[0] == 6); // found at slot 6
    free_result(&r1);
    PASS("hash_open_search: key found after probe");

    // 2. Search for 99 — NOT_FOUND
    AlgoResult r2 = hash_open_search(keys, 3, 10, 99);
    assert(strcmp(r2.status, "NOT_FOUND") == 0);
    free_result(&r2);
    PASS("hash_open_search: key not found");
}

// ==============================================================
//   NAIVE STRING MATCH TESTS
// ==============================================================

void test_naive_match() {
    // 1. text={1,2,3,2,1,2,3}, pattern={1,2,3}
    //    Matches at positions 0 and 4
    int text[]    = {1, 2, 3, 2, 1, 2, 3};
    int pattern[] = {1, 2, 3};
    AlgoResult r1 = naive_string_match(text, 7, pattern, 3);
    assert(strcmp(r1.status, "FOUND") == 0);
    assert(r1.outputSize == 2);
    assert(r1.output[0] == 0);
    assert(r1.output[1] == 4);
    free_result(&r1);
    PASS("naive: matches at positions 0 and 4");

    // 2. No match
    int pattern2[] = {9, 9, 9};
    AlgoResult r2 = naive_string_match(text, 7, pattern2, 3);
    assert(strcmp(r2.status, "NOT_FOUND") == 0);
    assert(r2.outputSize == 0);
    free_result(&r2);
    PASS("naive: no match");

    // 3. pat_len > text_len → INVALID_INPUT
    AlgoResult r3 = naive_string_match(pattern, 3, text, 7);
    assert(strcmp(r3.status, "INVALID_INPUT") == 0);
    free_result(&r3);
    PASS("naive: pat_len > text_len invalid");
}

// ==============================================================
//   KMP SEARCH TESTS
// ==============================================================

void test_kmp() {
    int text[]    = {1, 2, 3, 2, 1, 2, 3};
    int pattern[] = {1, 2, 3};

    // 1. Same as naive: matches at 0 and 4
    AlgoResult r1 = kmp_search(text, 7, pattern, 3);
    assert(strcmp(r1.status, "FOUND") == 0);
    assert(r1.outputSize == 2);
    assert(r1.output[0] == 0);
    assert(r1.output[1] == 4);
    free_result(&r1);
    PASS("kmp: matches at positions 0 and 4");

    // 2. No match
    int pattern2[] = {9, 9, 9};
    AlgoResult r2 = kmp_search(text, 7, pattern2, 3);
    assert(strcmp(r2.status, "NOT_FOUND") == 0);
    free_result(&r2);
    PASS("kmp: no match");

    // 3. Single char pattern: find all occurrences of {2}
    int text3[]    = {1, 2, 3, 2, 1, 2};
    int pattern3[] = {2};
    AlgoResult r3 = kmp_search(text3, 6, pattern3, 1);
    assert(strcmp(r3.status, "FOUND") == 0);
    assert(r3.outputSize == 3); // positions 1, 3, 5
    assert(r3.output[0] == 1);
    assert(r3.output[1] == 3);
    assert(r3.output[2] == 5);
    free_result(&r3);
    PASS("kmp: single char pattern finds all occurrences");
}

// ==============================================================
//   RABIN-KARP SEARCH TESTS
// ==============================================================

void test_rabin_karp() {
    int text[]    = {1, 2, 3, 2, 1, 2, 3};
    int pattern[] = {1, 2, 3};

    // 1. Matches at 0 and 4
    AlgoResult r1 = rabin_karp_search(text, 7, pattern, 3);
    assert(strcmp(r1.status, "FOUND") == 0);
    assert(r1.outputSize == 2);
    assert(r1.output[0] == 0);
    assert(r1.output[1] == 4);
    free_result(&r1);
    PASS("rabin_karp: matches at positions 0 and 4");

    // 2. No match
    int pattern2[] = {9, 9, 9};
    AlgoResult r2 = rabin_karp_search(text, 7, pattern2, 3);
    assert(strcmp(r2.status, "NOT_FOUND") == 0);
    free_result(&r2);
    PASS("rabin_karp: no match");
}

// ==============================================================
//   BONUS: All 3 string search algorithms compared
// ==============================================================

void test_string_search_agree() {
    // A larger test to compare all 3 on same input
    int text[]    = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 3, 5};
    int pattern[] = {5, 3, 5};
    // Expected matches: position 8 (5,3,5) and position 10 (5,3,5)
    int tlen = 13, plen = 3;

    AlgoResult rN  = naive_string_match(text, tlen, pattern, plen);
    AlgoResult rK  = kmp_search(text, tlen, pattern, plen);
    AlgoResult rRK = rabin_karp_search(text, tlen, pattern, plen);

    // All three must agree on count and positions
    assert(rN.outputSize == rK.outputSize);
    assert(rN.outputSize == rRK.outputSize);
    for (int i = 0; i < rN.outputSize; i++) {
        assert(rN.output[i] == rK.output[i]);
        assert(rN.output[i] == rRK.output[i]);
    }

    printf("[PASS] string search: naive/KMP/RK all agree (%d matches, naive steps=%ld, kmp steps=%ld)\n",
           rN.outputSize, rN.steps, rK.steps);

    free_result(&rN);
    free_result(&rK);
    free_result(&rRK);
}

int main(void) {
    printf("\n");
    printf("==============================================\n");
    printf("  SCAE Unit Test 5 -- Hashing & String Matching\n");
    printf("==============================================\n\n");

    printf("[ Hash Chaining ]\n");
    test_hash_chain();
    printf("\n");

    printf("[ Hash Chaining Search ]\n");
    test_hash_chain_search();
    printf("\n");

    printf("[ Hash Open Addressing ]\n");
    test_hash_open();
    printf("\n");

    printf("[ Hash Open Search ]\n");
    test_hash_open_search();
    printf("\n");

    printf("[ Naive String Match ]\n");
    test_naive_match();
    printf("\n");

    printf("[ KMP Search ]\n");
    test_kmp();
    printf("\n");

    printf("[ Rabin-Karp Search ]\n");
    test_rabin_karp();
    printf("\n");

    printf("[ All 3 String Search: Consistency Check ]\n");
    test_string_search_agree();
    printf("\n");

    run_np_tests();

    printf("==============================================\n");
    printf("  All Unit 5 tests passed! (Hashing + String Matching + NP-Complete)\n");
    printf("==============================================\n\n");

    return 0;
}
