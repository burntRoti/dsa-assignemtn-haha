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

    // TODO(Member 3): add tests, e.g.
    //  - topological order of a small DAG respects every edge u -> v
    //  - topologicalSort on undirected graph throws std::logic_error
    //  - Kosaraju: 3-cycle + separate vertex -> 2 SCCs, largest = 3
    //  - Kosaraju: single vertex graph -> 1 SCC
    //  - dead-end / trap detection on a small hand-made graph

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
