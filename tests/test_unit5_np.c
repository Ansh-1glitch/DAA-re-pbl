// ==============================================================
//   test_unit5_np.c — SCAE NP-Complete Algorithm Tests
//   Tests for: TSP Brute, TSP Greedy, Subset Sum
//   Called from test_unit5.c via run_np_tests()
// ==============================================================

#include "../scae.h"
#include <assert.h>

#define PASS(name) printf("[PASS] %s\n", name)

// ==============================================================
//   TSP BRUTE TESTS
// ==============================================================

static void test_tsp_brute() {
    // 1. Complete 4-city graph, all edges = 1
    //    Any tour visits 4 cities: 4 edges * 1 = cost 4
    int adj4[16] = {
        0, 1, 1, 1,
        1, 0, 1, 1,
        1, 1, 0, 1,
        1, 1, 1, 0
    };
    AlgoResult r1 = tsp_brute(adj4, 4);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.output[0] == 4);  // min cost = 4
    assert(r1.outputSize == 5); // V+1 = 5
    assert(r1.output[0] == 4 && r1.output[4] == 0); // starts and ends at 0
    assert(r1.steps > 0);
    free_result(&r1);
    PASS("tsp_brute: complete 4-city (cost=4)");

    // 2. Single city V=1 → cost=0
    int adj1[1] = {0};
    AlgoResult r2 = tsp_brute(adj1, 1);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.output[0] == 0);
    assert(r2.outputSize == 1);
    free_result(&r2);
    PASS("tsp_brute: single city (cost=0)");

    // 3. V > 12 → TOO_LARGE
    int dummy[1] = {0};
    AlgoResult r3 = tsp_brute(dummy, 13);
    assert(strcmp(r3.status, "TOO_LARGE") == 0);
    free_result(&r3);
    PASS("tsp_brute: V>12 TOO_LARGE");

    // 4. Graph with isolated city → no valid tour, output[0]=-1
    //    City 3 has no edges — no Hamiltonian cycle possible
    int adj_no[16] = {
        0, 1, 1, 0,
        1, 0, 1, 0,
        1, 1, 0, 0,
        0, 0, 0, 0   // city 3 isolated!
    };
    AlgoResult r4 = tsp_brute(adj_no, 4);
    assert(r4.output[0] == -1); // no valid tour
    free_result(&r4);
    PASS("tsp_brute: no valid tour (isolated city)");
}

// ==============================================================
//   TSP GREEDY TESTS
// ==============================================================

static void test_tsp_greedy() {
    // 1. Complete 4-city graph, all edges=1 → greedy also gives cost=4
    int adj4[16] = {
        0, 1, 1, 1,
        1, 0, 1, 1,
        1, 1, 0, 1,
        1, 1, 1, 0
    };
    AlgoResult r1 = tsp_greedy(adj4, 4);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.output[0] == 4);
    assert(r1.outputSize == 5);
    assert(r1.output[4] == 0); // returns to city 0
    free_result(&r1);
    PASS("tsp_greedy: complete 4-city (cost=4)");

    // 2. Single city V=1
    int adj1[1] = {0};
    AlgoResult r2 = tsp_greedy(adj1, 1);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.output[0] == 0);
    free_result(&r2);
    PASS("tsp_greedy: single city (cost=0)");

    // 3. Disconnected graph → NO_HAMILTONIAN_PATH
    //    City 2 isolated — greedy can't reach it
    int adj_disc[9] = {
        0, 1, 0,
        1, 0, 0,
        0, 0, 0  // city 2 isolated
    };
    AlgoResult r3 = tsp_greedy(adj_disc, 3);
    assert(strcmp(r3.status, "NO_HAMILTONIAN_PATH") == 0);
    free_result(&r3);
    PASS("tsp_greedy: disconnected graph");
}

// ==============================================================
//   SUBSET SUM TESTS
// ==============================================================

static void test_subset_sum() {
    // 1. Classic: arr={3,34,4,12,5,2}, target=9
    //    Subset {4,5} (indices 2,4) → sum=9 → SUBSET_FOUND
    int arr1[] = {3, 34, 4, 12, 5, 2};
    AlgoResult r1 = subset_sum(arr1, 6, 9);
    assert(strcmp(r1.status, "SUBSET_FOUND") == 0);
    assert(r1.output[0] == 1);
    assert(r1.steps > 0);
    // Verify the selected indices actually sum to 9
    int check_sum = 0;
    for (int i = 1; i < r1.outputSize; i++) check_sum += arr1[r1.output[i]];
    assert(check_sum == 9);
    free_result(&r1);
    PASS("subset_sum: {3,34,4,12,5,2} target=9 FOUND");

    // 2. No subset sums to 30 from {3,34,4,12,5,2}
    //    (34 > 30, remaining sum without 34 = 3+4+12+5+2 = 26 < 30)
    AlgoResult r2 = subset_sum(arr1, 6, 30);
    assert(strcmp(r2.status, "NO_SUBSET") == 0);
    assert(r2.output[0] == 0);
    free_result(&r2);
    PASS("subset_sum: {3,34,4,12,5,2} target=30 NOT FOUND");

    // 3. Single element match: arr={7}, target=7
    int arr3[] = {7};
    AlgoResult r3 = subset_sum(arr3, 1, 7);
    assert(strcmp(r3.status, "SUBSET_FOUND") == 0);
    assert(r3.output[0] == 1);
    free_result(&r3);
    PASS("subset_sum: single element match");

    // 4. n=0 → INVALID_INPUT
    AlgoResult r4 = subset_sum(arr1, 0, 9);
    assert(strcmp(r4.status, "INVALID_INPUT") == 0);
    free_result(&r4);
    PASS("subset_sum: n=0 invalid input");
}

// ==============================================================
//   BONUS: TSP Brute vs Greedy on n=10 complete graph
// ==============================================================

static void test_tsp_bonus() {
    // 10-city complete graph with varied weights (symmetric)
    int V = 10;
    int adj10[100];
    for (int i = 0; i < V; i++) {
        for (int j = 0; j < V; j++) {
            if (i == j) {
                adj10[i * V + j] = 0;
            } else {
                // Symmetric positive weights between 1 and 19
                int base = (i < j) ? (i * 3 + j * 7 + 5) % 19 + 1
                                   : (j * 3 + i * 7 + 5) % 19 + 1;
                adj10[i * V + j] = base;
            }
        }
    }

    AlgoResult rB = tsp_brute(adj10, V);
    AlgoResult rG = tsp_greedy(adj10, V);

    assert(strcmp(rB.status, "SUCCESS") == 0);
    assert(strcmp(rG.status, "SUCCESS") == 0);
    assert(rB.output[0] > 0); // Valid tour cost
    assert(rG.output[0] > 0);
    // Greedy uses FAR fewer comparisons than brute (9! vs 10*10)
    assert(rG.steps < rB.steps);

    long speedup = rB.steps / (rG.steps > 0 ? rG.steps : 1);
    printf("[PASS] TSP: brute n=10 steps=%ld (cost=%d), greedy steps=%ld (cost=%d) — greedy ~%ldx faster\n",
           rB.steps, rB.output[0], rG.steps, rG.output[0], speedup);

    free_result(&rB);
    free_result(&rG);
}

// ==============================================================
//   run_np_tests — called from test_unit5.c main()
// ==============================================================

void run_np_tests(void) {
    printf("[ TSP Brute Force ]\n");
    test_tsp_brute();
    printf("\n");

    printf("[ TSP Greedy (Nearest Neighbor) ]\n");
    test_tsp_greedy();
    printf("\n");

    printf("[ Subset Sum (NP-Complete) ]\n");
    test_subset_sum();
    printf("\n");

    printf("[ BONUS: Brute vs Greedy TSP (n=10) ]\n");
    test_tsp_bonus();
    printf("\n");
}
