// ==============================================================
//   test_unit4.c — SCAE Unit Tests: Greedy Algorithms
//   Tests for: Activity Selection, Job Sequencing, Knapsack Fractional
// ==============================================================

#include "../scae.h"
#include <assert.h>

#define PASS(name) printf("[PASS] %s\n", name)

// ==============================================================
//   ACTIVITY SELECTION TESTS
// ==============================================================

void test_activity_selection() {
    // 1. Classic 6-job example
    // Jobs sorted by finish: 0(f=2), 1(f=4), 2(f=6), 3(f=7), 4(f=9), 5(f=9)
    // Greedy picks: 0, 1, 3, 4 → 4 jobs
    int start[]  = {1, 3, 0, 5, 8, 5};
    int finish[] = {2, 4, 6, 7, 9, 9};
    AlgoResult r1 = activity_selection(start, finish, 6);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 4);
    assert(r1.steps > 0);
    // Verify first selected job is 0 (finish=2, earliest)
    assert(r1.output[0] == 0);
    free_result(&r1);
    PASS("activity_sel: classic 6-job example (4 selected)");

    // 2. Single job
    int s2[] = {0};
    int f2[] = {5};
    AlgoResult r2 = activity_selection(s2, f2, 1);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.outputSize == 1);
    free_result(&r2);
    PASS("activity_sel: single job");

    // 3. All overlapping (same start and finish)
    int s3[] = {0, 0, 0, 0};
    int f3[] = {5, 5, 5, 5};
    AlgoResult r3 = activity_selection(s3, f3, 4);
    assert(strcmp(r3.status, "SUCCESS") == 0);
    assert(r3.outputSize == 1); // Only one can be picked
    free_result(&r3);
    PASS("activity_sel: all overlapping jobs");

    // 4. n=0 invalid
    AlgoResult r4 = activity_selection(start, finish, 0);
    assert(strcmp(r4.status, "INVALID_INPUT") == 0);
    free_result(&r4);
    PASS("activity_sel: n=0 invalid input");
}

// ==============================================================
//   JOB SEQUENCING TESTS
// ==============================================================

void test_job_sequencing() {
    // 1. Classic example: profit={20,15,10,5,1}, deadline={2,2,1,3,3}
    // Sort by profit desc: jobs 0,1,2,3,4
    // Job 0 (profit=20, deadline=2): slot 1 (day 2 = index 1) ✓
    // Job 1 (profit=15, deadline=2): slot 0 (day 1 = index 0) ✓
    // Job 2 (profit=10, deadline=1): no free slot before day 1 ✗
    // Job 3 (profit=5,  deadline=3): slot 2 (day 3 = index 2) ✓
    // Scheduled: 3 jobs, total profit = 20+15+5 = 40
    int profit[]   = {20, 15, 10, 5, 1};
    int deadline[] = {2,  2,  1,  3, 3};
    AlgoResult r1 = job_sequencing(profit, deadline, 5);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 3);
    assert(r1.steps > 0);
    // Verify that job 2 (profit=10, deadline=1) is NOT scheduled
    int found_job2 = 0;
    for (int i = 0; i < r1.outputSize; i++) {
        if (r1.output[i] == 2) found_job2 = 1;
    }
    assert(found_job2 == 0);
    free_result(&r1);
    PASS("job_seq: classic 5-job example (3 scheduled)");

    // 2. Single job
    int p2[] = {100};
    int d2[] = {1};
    AlgoResult r2 = job_sequencing(p2, d2, 1);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.outputSize == 1);
    free_result(&r2);
    PASS("job_seq: single job");

    // 3. n=0 invalid
    AlgoResult r3 = job_sequencing(profit, deadline, 0);
    assert(strcmp(r3.status, "INVALID_INPUT") == 0);
    free_result(&r3);
    PASS("job_seq: n=0 invalid input");
}

// ==============================================================
//   KNAPSACK FRACTIONAL TESTS
// ==============================================================

void test_knapsack_fractional() {
    // 1. Classic: weight={10,20,30}, value={60,100,120}, capacity=50
    //    Ratios: 6.0, 5.0, 4.0 → take all of item 0 (w=10), item 1 (w=20)
    //    remaining = 20, take 20/30 of item 2 → value = 120 * (20/30) = 80
    //    Total = 60 + 100 + 80 = 240 → output[0] = 24000
    int w1[] = {10, 20, 30};
    int v1[] = {60, 100, 120};
    AlgoResult r1 = knapsack_fractional(w1, v1, 3, 50);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.output[0] == 24000);
    assert(r1.output[1] == 2); // 2 items fully taken
    assert(r1.outputSize == 2);
    free_result(&r1);
    PASS("knapsack_frac: classic 3-item example (240.0)");

    // 2. Capacity fits all items exactly
    //    weight={5,10,15}, value={10,20,30}, capacity=30
    //    All fit: total = 60 → output[0] = 6000
    int w2[] = {5, 10, 15};
    int v2[] = {10, 20, 30};
    AlgoResult r2 = knapsack_fractional(w2, v2, 3, 30);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.output[0] == 6000);
    assert(r2.output[1] == 3); // all 3 fully taken
    free_result(&r2);
    PASS("knapsack_frac: exact capacity fit");

    // 3. n=0 invalid
    AlgoResult r3 = knapsack_fractional(w1, v1, 0, 50);
    assert(strcmp(r3.status, "INVALID_INPUT") == 0);
    free_result(&r3);
    PASS("knapsack_frac: n=0 invalid input");

    // 4. Single item, capacity less than weight
    //    weight={10}, value={100}, capacity=5
    //    fraction = 5/10 = 0.5, total = 50.0 → output[0] = 5000
    int w4[] = {10};
    int v4[] = {100};
    AlgoResult r4 = knapsack_fractional(w4, v4, 1, 5);
    assert(strcmp(r4.status, "SUCCESS") == 0);
    assert(r4.output[0] == 5000);
    assert(r4.output[1] == 0); // 0 items fully taken
    free_result(&r4);
    PASS("knapsack_frac: single item fractional");
}

// ==============================================================
//   KNAPSACK 0/1 TESTS
// ==============================================================

void test_knapsack_01() {
    // 1. Classic: weight={1,3,4,5}, value={1,4,5,7}, capacity=7
    //    DP gives max_value=9 (items 1+2: w=3+4=7, v=4+5=9)
    int w1[] = {1, 3, 4, 5};
    int v1[] = {1, 4, 5, 7};
    AlgoResult r1 = knapsack_01(w1, v1, 4, 7);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.output[0] == 9);
    assert(r1.output[1] == 2); // 2 items selected
    assert(r1.steps > 0);
    free_result(&r1);
    PASS("knapsack_01: classic (max=9)");

    // 2. Single item fits
    int w2[] = {3};
    int v2[] = {10};
    AlgoResult r2 = knapsack_01(w2, v2, 1, 5);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.output[0] == 10);
    free_result(&r2);
    PASS("knapsack_01: single item fits");

    // 3. Single item doesn't fit
    AlgoResult r3 = knapsack_01(w2, v2, 1, 2);
    assert(strcmp(r3.status, "SUCCESS") == 0);
    assert(r3.output[0] == 0);
    free_result(&r3);
    PASS("knapsack_01: single item doesn't fit");

    // 4. n=0 invalid
    AlgoResult r4 = knapsack_01(w1, v1, 0, 7);
    assert(strcmp(r4.status, "INVALID_INPUT") == 0);
    free_result(&r4);
    PASS("knapsack_01: n=0 invalid input");

    // 5. TOO_LARGE: n*capacity > 10M
    int wbig[1] = {1};
    int vbig[1] = {1};
    AlgoResult r5 = knapsack_01(wbig, vbig, 1000, 20000);
    assert(strcmp(r5.status, "TOO_LARGE") == 0);
    free_result(&r5);
    PASS("knapsack_01: TOO_LARGE");
}

// ==============================================================
//   HUFFMAN ENCODE TESTS
// ==============================================================

void test_huffman_encode() {
    // 1. Classic 6-char example
    //    freq={5,9,12,13,16,45}
    //    Expected: char 5 (freq=45) gets code length 1 (most frequent)
    //              char 0 (freq=5)  gets code length >= 3 (least frequent)
    //    outputSize = n+1 = 7 (6 lengths + total bits)
    int f1[] = {5, 9, 12, 13, 16, 45};
    AlgoResult r1 = huffman_encode(f1, 6);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 7);
    assert(r1.output[5] == 1);     // freq=45 gets shortest code
    assert(r1.output[0] >= 3);     // freq=5 gets longer code
    assert(r1.output[6] > 0);      // total bits > 0
    free_result(&r1);
    PASS("huffman: 6-char classic");

    // 2. Single char → code length = 1
    int f2[] = {100};
    AlgoResult r2 = huffman_encode(f2, 1);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.output[0] == 1);
    free_result(&r2);
    PASS("huffman: single char");

    // 3. n=0 invalid
    AlgoResult r3 = huffman_encode(f1, 0);
    assert(strcmp(r3.status, "INVALID_INPUT") == 0);
    free_result(&r3);
    PASS("huffman: n=0 invalid input");
}

// ==============================================================
//   LCS TESTS
// ==============================================================

void test_lcs() {
    // 1. Classic: LCS = {1,3,5,7,8}, length=5
    int s1[] = {1, 3, 4, 5, 6, 7, 8};
    int s2[] = {1, 3, 5, 7, 8, 9, 10};
    AlgoResult r1 = lcs(s1, 7, s2, 7);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.output[0] == 5);
    assert(r1.outputSize == 6);
    // Verify actual LCS elements: 1,3,5,7,8
    int exp1[] = {1, 3, 5, 7, 8};
    for (int i = 0; i < 5; i++) assert(r1.output[i + 1] == exp1[i]);
    free_result(&r1);
    PASS("lcs: classic (length=5)");

    // 2. No common elements
    int sa[] = {1, 2, 3};
    int sb[] = {4, 5, 6};
    AlgoResult r2 = lcs(sa, 3, sb, 3);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.output[0] == 0);
    free_result(&r2);
    PASS("lcs: no common elements");

    // 3. Identical sequences → LCS = whole sequence
    int sc[] = {7, 8, 9};
    AlgoResult r3 = lcs(sc, 3, sc, 3);
    assert(r3.output[0] == 3);
    free_result(&r3);
    PASS("lcs: identical sequences");

    // 4. len1=0 invalid
    AlgoResult r4 = lcs(sa, 0, sb, 3);
    assert(strcmp(r4.status, "INVALID_INPUT") == 0);
    free_result(&r4);
    PASS("lcs: len1=0 invalid input");
}

// ==============================================================
//   MATRIX CHAIN ORDER TESTS
// ==============================================================

void test_matrix_chain_order() {
    // 1. Classic: dims={1,2,3,4}, 3 matrices (1x2, 2x3, 3x4)
    //    (A*B)*C: 1*2*3 + 1*3*4 = 6 + 12 = 18
    //    A*(B*C): 2*3*4 + 1*2*4 = 24 + 8 = 32
    //    Min = 18
    int d1[] = {1, 2, 3, 4};
    AlgoResult r1 = matrix_chain_order(d1, 3);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.output[0] == 18);
    assert(r1.outputSize == 1 + 3*3);
    free_result(&r1);
    PASS("matrix_chain: 3-matrix classic (min=18)");

    // 2. Two matrices: dims={10,30,5}
    //    Only one way: 10*30*5 = 1500
    int d2[] = {10, 30, 5};
    AlgoResult r2 = matrix_chain_order(d2, 2);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.output[0] == 1500);
    free_result(&r2);
    PASS("matrix_chain: 2-matrix (1500)");

    // 3. Single matrix n=1 → min ops = 0
    int d3[] = {5, 10};
    AlgoResult r3 = matrix_chain_order(d3, 1);
    assert(strcmp(r3.status, "SUCCESS") == 0);
    assert(r3.output[0] == 0);
    free_result(&r3);
    PASS("matrix_chain: single matrix (0 ops)");

    // 4. n=0 invalid
    AlgoResult r4 = matrix_chain_order(d1, 0);
    assert(strcmp(r4.status, "INVALID_INPUT") == 0);
    free_result(&r4);
    PASS("matrix_chain: n=0 invalid input");
}

int main(void) {
    printf("\n");
    printf("==============================================\n");
    printf("  SCAE Unit Test 4 -- Greedy + DP Algorithms\n");
    printf("==============================================\n\n");

    printf("[ Activity Selection ]\n");
    test_activity_selection();
    printf("\n");

    printf("[ Job Sequencing ]\n");
    test_job_sequencing();
    printf("\n");

    printf("[ Knapsack Fractional ]\n");
    test_knapsack_fractional();
    printf("\n");

    printf("[ Knapsack 0/1 ]\n");
    test_knapsack_01();
    printf("\n");

    printf("[ Huffman Encoding ]\n");
    test_huffman_encode();
    printf("\n");

    printf("[ LCS ]\n");
    test_lcs();
    printf("\n");

    printf("[ Matrix Chain Order ]\n");
    test_matrix_chain_order();
    printf("\n");

    printf("==============================================\n");
    printf("  All Unit 4 tests passed! (Greedy + DP)\n");
    printf("==============================================\n\n");

    return 0;
}
