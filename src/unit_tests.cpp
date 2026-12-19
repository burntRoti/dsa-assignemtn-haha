// ============================================================
// unit_tests.cpp: edge-case assertions (cycles, disconnected, empty)
// Each member ONLY edits their own function below -> no merge conflicts.
// Run: make test
// ============================================================
#include <cassert>
#include <cmath>
#include <iostream>
#include "Graph.hpp"
#include "ShortestPath.hpp"
#include "NetworkOpt.hpp"
#include "DagAnalytics.hpp"

// ==================== Member 1: Module A + B ====================
void testModuleAB() {
    // Example test (reference code): invalid vertex count throws
    bool threw = false;
    try { Graph g(0); } catch (const std::invalid_argument&) { threw = true; }
    assert(threw);

    // TODO(Member 1): add tests, e.g.
    //  - BFS distances on a small path graph, bipartite true/false (even/odd cycle)
    //  - disconnected graph: unreachable vertices have dist -1 / INF, empty path
    //  - Dijkstra on the 6-hub city network: dist(0 -> 5) == 14.0, path 0 2 1 3 4 5
    //  - Bellman-Ford with negative edge (no cycle) and with a negative cycle
    //  - A* distance == Dijkstra distance on generateGeometricGraph(...)
    //  - toAdjacencyMatrix / isDense on a tiny graph

    std::cout << "[PASS] Module A + B\n";
}
// ================== end Member 1 ==================


// ==================== Member 2: Module C ====================
void testModuleC() {
    // Example test (reference code): DSU unions reduce component count
    DisjointSetUnion dsu(4);
    assert(dsu.unite(0, 1));
    assert(!dsu.unite(1, 0));
    assert(dsu.getComponentCount() == 3);

    // TODO(Member 2): add tests, e.g.
    //  - Kruskal on a known graph: exact total cost and V-1 edges
    //  - Kruskal on a disconnected graph: isConnected == false
    //  - Kruskal on a directed graph throws std::logic_error
    //  - Edmonds-Karp on a textbook network with known max flow (e.g. CLRS = 23)
    //  - Edmonds-Karp when sink is unreachable: maxFlow == 0
    //  - sum of capacities of minCutEdges == maxFlow

    std::cout << "[PASS] Module C\n";
}
// ================== end Member 2 ==================


// ==================== Member 3: Module D ====================
void testModuleD() {
    // Example test (reference code): a cycle has no topological order
    Graph cyc(3, true);
    cyc.addEdge(0, 1);
    cyc.addEdge(1, 2);
    cyc.addEdge(2, 0);
    assert(DagAnalytics::topologicalSort(cyc).empty());

    // Topological order of a DAG respects every edge u -> v
    Graph dag(6, true);
    dag.addEdge(0, 2); dag.addEdge(1, 2); dag.addEdge(2, 3);
    dag.addEdge(2, 4); dag.addEdge(3, 5); dag.addEdge(4, 5);
    auto order = DagAnalytics::topologicalSort(dag);
    assert(order.size() == 6);
    std::vector<int> pos(6);
    for (int i = 0; i < 6; ++i) pos[order[i]] = i;
    for (int u = 0; u < 6; ++u)
        for (const auto& e : dag.getNeighbors(u)) assert(pos[u] < pos[e.to]);

    // Undirected graph is rejected by both algorithms
    Graph und(3, false);
    bool threw = false;
    try { DagAnalytics::topologicalSort(und); } catch (const std::logic_error&) { threw = true; }
    assert(threw);
    threw = false;
    try { DagAnalytics::kosarajuSCC(und); } catch (const std::logic_error&) { threw = true; }
    assert(threw);

    // 3-cycle + lone vertex -> 2 SCCs, largest = 3
    Graph g4(4, true);
    g4.addEdge(0, 1); g4.addEdge(1, 2); g4.addEdge(2, 0);
    auto s4 = DagAnalytics::kosarajuSCC(g4);
    assert(s4.numComponents == 2);
    assert(s4.largestComponentSize == 3);
    assert(s4.componentId[0] == s4.componentId[1] && s4.componentId[1] == s4.componentId[2]);
    assert(s4.componentId[3] != s4.componentId[0]);

    // Single vertex -> 1 SCC, it is a dead end but not a trap (only one SCC)
    auto s1 = DagAnalytics::kosarajuSCC(Graph(1, true));
    assert(s1.numComponents == 1 && s1.largestComponentSize == 1);
    assert(s1.deadEndStations.size() == 1 && s1.trapStations.empty());

    // Dead ends and traps: {0,1,2} -> {3,4} -> 5
    Graph roads(6, true);
    roads.addEdge(0, 1); roads.addEdge(1, 2); roads.addEdge(2, 0); roads.addEdge(2, 3);
    roads.addEdge(3, 4); roads.addEdge(4, 3); roads.addEdge(4, 5);
    auto sr = DagAnalytics::kosarajuSCC(roads);
    assert(sr.numComponents == 3 && sr.largestComponentSize == 3);
    assert(sr.deadEndStations == std::vector<int>{5});
    assert(sr.trapStations == std::vector<int>{5});

    // Large path graph: iterative DFS must not overflow the call stack
    const int N = 100000;
    Graph path(N, true);
    for (int i = 0; i + 1 < N; ++i) path.addEdge(i, i + 1);
    assert(DagAnalytics::kosarajuSCC(path).numComponents == N);

    std::cout << "[PASS] Module D\n";
}
// ================== end Member 3 ==================


int main() {
    testModuleAB();
    testModuleC();
    testModuleD();
    std::cout << "All tests passed.\n";
    return 0;
}
