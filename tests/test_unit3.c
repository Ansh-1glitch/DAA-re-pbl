// ==============================================================
//   test_unit3.c — SCAE Unit Tests: Graph Algorithms
//   Tests for: BFS and DFS routines
// ==============================================================

#include "../scae.h"
#include <assert.h>
#include <stdlib.h>

#define PASS(name) printf("[PASS] %s\n", name)

// Helper for arrays equality
static int arrays_equal(int* a, int* b, int n) {
    for (int i = 0; i < n; i++) {
        if (a[i] != b[i]) return 0;
    }
    return 1;
}

// ==============================================================
//   BFS TESTS
// ==============================================================

void test_bfs_traversal() {
    // 1. Linear graph 0-1-2-3
    // adjMatrix of size 4x4
    int adj1[16] = {0};
    adj1[0*4+1] = 1; adj1[1*4+0] = 1;
    adj1[1*4+2] = 1; adj1[2*4+1] = 1;
    adj1[2*4+3] = 1; adj1[3*4+2] = 1;
    AlgoResult r1 = bfs_traversal(adj1, 4, 0);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 4);
    int exp1[] = {0, 1, 2, 3};
    assert(arrays_equal(r1.output, exp1, 4));
    free_result(&r1);
    PASS("bfs: linear 0-1-2-3");

    // 2. Disconnected: 0-1 connected, 2-3 connected separately
    int adj2[16] = {0};
    adj2[0*4+1] = 1; adj2[1*4+0] = 1;
    adj2[2*4+3] = 1; adj2[3*4+2] = 1;
    AlgoResult r2 = bfs_traversal(adj2, 4, 0);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.outputSize == 2);
    int exp2[] = {0, 1};
    assert(arrays_equal(r2.output, exp2, 2));
    free_result(&r2);
    PASS("bfs: disconnected src=0");

    // 3. Single node V=1
    int adj3[1] = {0};
    AlgoResult r3 = bfs_traversal(adj3, 1, 0);
    assert(strcmp(r3.status, "SUCCESS") == 0);
    assert(r3.outputSize == 1);
    assert(r3.output[0] == 0);
    free_result(&r3);
    PASS("bfs: single node");

    // 4. Invalid src=-1
    AlgoResult r4 = bfs_traversal(adj1, 4, -1);
    assert(strcmp(r4.status, "INVALID_INPUT") == 0);
    free_result(&r4);
    PASS("bfs: invalid src");
}

void test_bfs_shortest_path_hops() {
    // 1. Linear 0-1-2-3, 0 to 3
    int adj1[16] = {0};
    adj1[0*4+1] = 1; adj1[1*4+0] = 1;
    adj1[1*4+2] = 1; adj1[2*4+1] = 1;
    adj1[2*4+3] = 1; adj1[3*4+2] = 1;
    AlgoResult r1 = bfs_shortest_path_hops(adj1, 4, 0, 3);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 4);
    int exp1[] = {0, 1, 2, 3};
    assert(arrays_equal(r1.output, exp1, 4));
    free_result(&r1);
    PASS("bfs_path: linear 0 to 3");

    // 2. src == dst (2 to 2)
    AlgoResult r2 = bfs_shortest_path_hops(adj1, 4, 2, 2);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.outputSize == 1);
    assert(r2.output[0] == 2);
    free_result(&r2);
    PASS("bfs_path: src==dst");

    // 3. Disconnected, unreachable
    int adj3[16] = {0};
    adj3[0*4+1] = 1; adj3[1*4+0] = 1;
    adj3[2*4+3] = 1; adj3[3*4+2] = 1;
    AlgoResult r3 = bfs_shortest_path_hops(adj3, 4, 0, 3);
    assert(strcmp(r3.status, "NOT_REACHABLE") == 0);
    assert(r3.outputSize == 1);
    assert(r3.output[0] == -1);
    free_result(&r3);
    PASS("bfs_path: NOT_REACHABLE");

    // 4. Direct edge 0->2
    int adj4[16] = {0};
    adj4[0*4+1] = 1; adj4[1*4+0] = 1;
    adj4[0*4+2] = 1; adj4[2*4+0] = 1;
    AlgoResult r4 = bfs_shortest_path_hops(adj4, 4, 0, 2);
    assert(strcmp(r4.status, "SUCCESS") == 0);
    assert(r4.outputSize == 2);
    int exp4[] = {0, 2};
    assert(arrays_equal(r4.output, exp4, 2));
    free_result(&r4);
    PASS("bfs_path: direct edge");
}

// ==============================================================
//   DFS TESTS
// ==============================================================

void test_dfs_traversal() {
    int adj1[16] = {0};
    adj1[0*4+1] = 1; adj1[1*4+0] = 1;
    adj1[1*4+2] = 1; adj1[2*4+1] = 1;
    adj1[2*4+3] = 1; adj1[3*4+2] = 1;
    AlgoResult r1 = dfs_traversal(adj1, 4, 0);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 4);
    // Path may vary depending on neighbor push order, but size should be 4
    free_result(&r1);
    PASS("dfs: linear 0-1-2-3");

    int adj3[1] = {0};
    AlgoResult r3 = dfs_traversal(adj3, 1, 0);
    assert(r3.outputSize == 1 && r3.output[0] == 0);
    free_result(&r3);
    PASS("dfs: single node");

    AlgoResult r4 = dfs_traversal(adj1, 4, -1);
    assert(strcmp(r4.status, "INVALID_INPUT") == 0);
    free_result(&r4);
    PASS("dfs: invalid src");
}

void test_has_cycle() {
    // 1. Cycle (0->1->2->0)
    int adj1[9] = {0};
    adj1[0*3+1] = 1;
    adj1[1*3+2] = 1;
    adj1[2*3+0] = 1;
    AlgoResult r1 = has_cycle(adj1, 3);
    assert(strcmp(r1.status, "CYCLE_FOUND") == 0);
    assert(r1.output[0] == 1);
    free_result(&r1);
    PASS("has_cycle: 0->1->2->0");

    // 2. DAG (0->1->2, 0->2)
    int adj2[9] = {0};
    adj2[0*3+1] = 1;
    adj2[1*3+2] = 1;
    adj2[0*3+2] = 1;
    AlgoResult r2 = has_cycle(adj2, 3);
    assert(strcmp(r2.status, "NO_CYCLE") == 0);
    assert(r2.output[0] == 0);
    free_result(&r2);
    PASS("has_cycle: DAG no cycle");

    // 3. Single node
    int adj3[1] = {0};
    AlgoResult r3 = has_cycle(adj3, 1);
    assert(strcmp(r3.status, "NO_CYCLE") == 0);
    free_result(&r3);
    PASS("has_cycle: single node");
}

void test_count_components() {
    // 1. Fully connected
    int adj1[9] = {0};
    adj1[0*3+1] = 1; adj1[1*3+0] = 1;
    adj1[1*3+2] = 1; adj1[2*3+1] = 1;
    AlgoResult r1 = count_components(adj1, 3);
    assert(r1.output[0] == 1);
    free_result(&r1);
    PASS("count_components: fully connected");

    // 2. Two components (0-1, 2)
    int adj2[9] = {0};
    adj2[0*3+1] = 1; adj2[1*3+0] = 1;
    AlgoResult r2 = count_components(adj2, 3);
    assert(r2.output[0] == 2);
    free_result(&r2);
    PASS("count_components: 2 components");

    // 3. 4 isolated nodes
    int adj3[16] = {0};
    AlgoResult r3 = count_components(adj3, 4);
    assert(r3.output[0] == 4);
    free_result(&r3);
    PASS("count_components: 4 isolated nodes");
}

// ==============================================================
//   DIJKSTRA TESTS
// ==============================================================

void test_dijkstra() {
    // 1. Linear graph 0-1-2-3 (weight=1 each), src=0 dst=3
    int adj1[16] = {0};
    adj1[0*4+1] = 1; adj1[1*4+2] = 1; adj1[2*4+3] = 1;
    AlgoResult r1 = dijkstra(adj1, 4, 0, 3);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 4);
    int exp1[] = {0, 1, 2, 3};
    assert(arrays_equal(r1.output, exp1, 4));
    free_result(&r1);
    PASS("dijkstra: linear 0-1-2-3");

    // 2. src==dst
    AlgoResult r2 = dijkstra(adj1, 4, 2, 2);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.outputSize == 1 && r2.output[0] == 2);
    free_result(&r2);
    PASS("dijkstra: src==dst");

    // 3. Unreachable dst
    int adj3[16] = {0};
    adj3[0*4+1] = 1; adj3[2*4+3] = 1;
    AlgoResult r3 = dijkstra(adj3, 4, 0, 3);
    assert(strcmp(r3.status, "NOT_REACHABLE") == 0);
    assert(r3.outputSize == 1 && r3.output[0] == -1);
    free_result(&r3);
    PASS("dijkstra: NOT_REACHABLE");

    // 4. Direct shorter path exists: 0->2 (weight=1), 0->1->2 (weight=10)
    int adj4[9] = {0};
    adj4[0*3+1] = 10;
    adj4[1*3+2] = 10;
    adj4[0*3+2] = 1;
    AlgoResult r4 = dijkstra(adj4, 3, 0, 2);
    assert(strcmp(r4.status, "SUCCESS") == 0);
    assert(r4.outputSize == 2);
    int exp4[] = {0, 2};
    assert(arrays_equal(r4.output, exp4, 2));
    free_result(&r4);
    PASS("dijkstra: direct shorter path");

    // 5. Invalid input
    AlgoResult r5 = dijkstra(adj4, 3, -1, 2);
    assert(strcmp(r5.status, "INVALID_INPUT") == 0);
    free_result(&r5);
    PASS("dijkstra: invalid input");
}

// ==============================================================
//   BELLMAN-FORD TESTS
// ==============================================================

void test_bellman_ford() {
    // 1. Linear graph
    int adj1[16] = {0};
    adj1[0*4+1] = 1; adj1[1*4+2] = 1; adj1[2*4+3] = 1;
    AlgoResult r1 = bellman_ford(adj1, 4, 0, 3);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 4);
    int exp1[] = {0, 1, 2, 3};
    assert(arrays_equal(r1.output, exp1, 4));
    free_result(&r1);
    PASS("bellman_ford: linear graph");

    // 2. Negative weight but no negative cycle
    int adj2[9] = {0};
    adj2[0*3+1] = 5;
    adj2[1*3+2] = -2;
    adj2[0*3+2] = 4;
    AlgoResult r2 = bellman_ford(adj2, 3, 0, 2);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    int exp2[] = {0, 1, 2}; // 5 + (-2) = 3 which is < 4
    assert(arrays_equal(r2.output, exp2, 3));
    free_result(&r2);
    PASS("bellman_ford: negative weight but no cycle");

    // 3. Graph WITH negative cycle
    int adj3[9] = {0};
    adj3[0*3+1] = 1;
    adj3[1*3+2] = -1;
    adj3[2*3+1] = -1;
    AlgoResult r3 = bellman_ford(adj3, 3, 0, 2);
    assert(strcmp(r3.status, "NEGATIVE_CYCLE") == 0);
    free_result(&r3);
    PASS("bellman_ford: negative cycle");

    // 4. Unreachable
    int adj4[4] = {0};
    AlgoResult r4 = bellman_ford(adj4, 2, 0, 1);
    assert(strcmp(r4.status, "NOT_REACHABLE") == 0);
    free_result(&r4);
    PASS("bellman_ford: NOT_REACHABLE");
}

// ==============================================================
//   FLOYD-WARSHALL TESTS
// ==============================================================

void test_floyd_warshall() {
    // 1. 3-node graph: verify dist[0][2]
    int adj1[9] = {0};
    adj1[0*3+1] = 5;
    adj1[1*3+2] = 3;
    adj1[0*3+2] = 10;
    AlgoResult r1 = floyd_warshall(adj1, 3);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.output[0*3+2] == 8);
    free_result(&r1);
    PASS("floyd_warshall: 3-node shortest path");

    // 2. Disconnected node
    int adj2[4] = {0};
    AlgoResult r2 = floyd_warshall(adj2, 2);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.output[0*2+1] == (INT_MAX/2));
    free_result(&r2);
    PASS("floyd_warshall: disconnected unreachable");

    // 3. Negative cycle detection
    int adj3[9] = {0};
    adj3[0*3+1] = 1;
    adj3[1*3+2] = -1;
    adj3[2*3+1] = -1;
    AlgoResult r3 = floyd_warshall(adj3, 3);
    assert(strcmp(r3.status, "NEGATIVE_CYCLE") == 0);
    free_result(&r3);
    PASS("floyd_warshall: negative cycle detection");

    // 4. V=0
    AlgoResult r4 = floyd_warshall(adj3, 0);
    assert(strcmp(r4.status, "INVALID_INPUT") == 0);
    free_result(&r4);
    PASS("floyd_warshall: V=0 invalid");
}

// ==============================================================
//   KRUSKAL MST TESTS
// ==============================================================

void test_kruskal_mst() {
    // 1. Simple triangle
    int adj1[9] = {0};
    adj1[0*3+1] = 1; adj1[1*3+0] = 1;
    adj1[1*3+2] = 2; adj1[2*3+1] = 2;
    adj1[0*3+2] = 3; adj1[2*3+0] = 3;
    AlgoResult r1 = kruskal_mst(adj1, 3);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 4);
    assert(r1.steps > 0);
    free_result(&r1);
    PASS("kruskal: triangle graph");

    // 2. Linear graph 0-1-2-3
    int adj2[16] = {0};
    adj2[0*4+1] = 1; adj2[1*4+0] = 1;
    adj2[1*4+2] = 2; adj2[2*4+1] = 2;
    adj2[2*4+3] = 3; adj2[3*4+2] = 3;
    AlgoResult r2 = kruskal_mst(adj2, 4);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.outputSize == 6);
    free_result(&r2);
    PASS("kruskal: linear graph");

    // 3. Disconnected graph
    int adj3[9] = {0};
    adj3[0*3+1] = 1; adj3[1*3+0] = 1;
    AlgoResult r3 = kruskal_mst(adj3, 3);
    assert(strcmp(r3.status, "DISCONNECTED") == 0);
    free_result(&r3);
    PASS("kruskal: disconnected graph");

    // 4. Single node V=1
    int adj4[1] = {0};
    AlgoResult r4 = kruskal_mst(adj4, 1);
    assert(strcmp(r4.status, "SUCCESS") == 0);
    assert(r4.outputSize == 0);
    free_result(&r4);
    PASS("kruskal: single node");

    // 5. V=0
    AlgoResult r5 = kruskal_mst(adj3, 0);
    assert(strcmp(r5.status, "INVALID_INPUT") == 0);
    free_result(&r5);
    PASS("kruskal: invalid input");
}

// ==============================================================
//   PRIM MST TESTS
// ==============================================================

void test_prim_mst() {
    // 1. Simple triangle
    int adj1[9] = {0};
    adj1[0*3+1] = 1; adj1[1*3+0] = 1;
    adj1[1*3+2] = 2; adj1[2*3+1] = 2;
    adj1[0*3+2] = 3; adj1[2*3+0] = 3;
    AlgoResult r1 = prim_mst(adj1, 3);
    assert(strcmp(r1.status, "SUCCESS") == 0);
    assert(r1.outputSize == 4);
    free_result(&r1);
    PASS("prim: triangle graph");

    // 2. Linear graph
    int adj2[16] = {0};
    adj2[0*4+1] = 1; adj2[1*4+0] = 1;
    adj2[1*4+2] = 2; adj2[2*4+1] = 2;
    adj2[2*4+3] = 3; adj2[3*4+2] = 3;
    AlgoResult r2 = prim_mst(adj2, 4);
    assert(strcmp(r2.status, "SUCCESS") == 0);
    assert(r2.outputSize == 6);
    free_result(&r2);
    PASS("prim: linear graph");

    // 3. Disconnected graph
    int adj3[9] = {0};
    adj3[0*3+1] = 1; adj3[1*3+0] = 1;
    AlgoResult r3 = prim_mst(adj3, 3);
    assert(strcmp(r3.status, "DISCONNECTED") == 0);
    free_result(&r3);
    PASS("prim: disconnected graph");

    // 4. Single node V=1
    int adj4[1] = {0};
    AlgoResult r4 = prim_mst(adj4, 1);
    assert(strcmp(r4.status, "SUCCESS") == 0);
    assert(r4.outputSize == 0);
    free_result(&r4);
    PASS("prim: single node");
}

void test_kruskal_vs_prim() {
    // 4-node complete graph
    int adj1[16] = {
        0, 2, 4, 1,
        2, 0, 3, 5,
        4, 3, 0, 6,
        1, 5, 6, 0
    };
    
    AlgoResult rK = kruskal_mst(adj1, 4);
    AlgoResult rP = prim_mst(adj1, 4);

    assert(rK.outputSize == 6);
    assert(rP.outputSize == 6);

    int totalK = 0;
    for (int i=0; i<rK.outputSize/2; i++) {
        int u = rK.output[i*2];
        int v = rK.output[i*2+1];
        totalK += adj1[u*4 + v];
    }

    int totalP = 0;
    for (int i=0; i<rP.outputSize/2; i++) {
        int u = rP.output[i*2];
        int v = rP.output[i*2+1];
        totalP += adj1[u*4 + v];
    }

    assert(totalK == totalP);
    
    free_result(&rK);
    free_result(&rP);
    PASS("kruskal vs prim: same MST cost on 4-node graph");
}

int main(void) {
    printf("\n");
    printf("==============================================\n");
    printf("  SCAE Unit Test 3 -- Graph Algorithms\n");
    printf("==============================================\n\n");

    printf("[ BFS Traversal ]\n");
    test_bfs_traversal();
    printf("\n");

    printf("[ BFS Shortest Path (Hops) ]\n");
    test_bfs_shortest_path_hops();
    printf("\n");

    printf("[ DFS Traversal ]\n");
    test_dfs_traversal();
    printf("\n");

    printf("[ DFS Cycle Detection ]\n");
    test_has_cycle();
    printf("\n");

    printf("[ Count Connected Components ]\n");
    test_count_components();
    printf("\n");

    printf("[ Dijkstra ]\n");
    test_dijkstra();
    printf("\n");

    printf("[ Bellman-Ford ]\n");
    test_bellman_ford();
    printf("\n");

    printf("[ Floyd-Warshall ]\n");
    test_floyd_warshall();
    printf("\n");

    printf("[ Kruskal MST ]\n");
    test_kruskal_mst();
    printf("\n");

    printf("[ Prim MST ]\n");
    test_prim_mst();
    test_kruskal_vs_prim();
    printf("\n");

    printf("==============================================\n");
    printf("  All Unit 3 tests passed! (BFS+DFS+ShortestPaths+MST)\n");
    printf("==============================================\n\n");

    return 0;
}
