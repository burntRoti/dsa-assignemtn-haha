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

    // Kruskal on a known undirected graph
    Graph kGraph(4, false);
    kGraph.addEdge(0, 1, 1.0);
    kGraph.addEdge(1, 2, 2.0);
    kGraph.addEdge(2, 3, 3.0);
    kGraph.addEdge(0, 3, 10.0);
    kGraph.addEdge(0, 2, 5.0);
    auto mst = NetworkOptimizer::computeKruskalMST(kGraph);
    assert(mst.isConnected);
    assert(static_cast<int>(mst.mstEdges.size()) == 3);
    assert(std::abs(mst.totalCost - 6.0) < 1e-6);

    // Kruskal on disconnected graph
    Graph kDisc(4, false);
    kDisc.addEdge(0, 1, 1.0);
    kDisc.addEdge(2, 3, 2.0);
    auto mstDisc = NetworkOptimizer::computeKruskalMST(kDisc);
    assert(!mstDisc.isConnected);

    // Kruskal on directed graph throws
    Graph kDir(3, true);
    kDir.addEdge(0, 1, 1.0);
    bool kThrew = false;
    try { NetworkOptimizer::computeKruskalMST(kDir); } catch (const std::logic_error&) { kThrew = true; }
    assert(kThrew);

    // Edmonds-Karp on CLRS textbook graph: max flow = 23
    Graph clrs(6, true);
    clrs.addEdge(0, 1, 1.0, 16);
    clrs.addEdge(0, 2, 1.0, 13);
    clrs.addEdge(1, 2, 1.0, 10);
    clrs.addEdge(1, 3, 1.0, 12);
    clrs.addEdge(2, 1, 1.0, 4);
    clrs.addEdge(2, 4, 1.0, 14);
    clrs.addEdge(3, 2, 1.0, 9);
    clrs.addEdge(3, 5, 1.0, 20);
    clrs.addEdge(4, 3, 1.0, 7);
    clrs.addEdge(4, 5, 1.0, 4);
    auto mf = NetworkOptimizer::edmondsKarp(clrs, 0, 5);
    assert(mf.maxFlow == 23);

    // sum of capacities of min-cut edges must equal maxFlow
    long long cutCap = 0;
    for (const auto& [u, v] : mf.minCutEdges) {
        for (const auto& e : clrs.getNeighbors(u)) {
            if (e.to == v) cutCap += e.capacity;
        }
    }
    assert(cutCap == mf.maxFlow);

    // unreachable sink gives maxFlow 0
    Graph unreach(3, true);
    unreach.addEdge(0, 1, 1.0, 5);
    auto mf0 = NetworkOptimizer::edmondsKarp(unreach, 0, 2);
    assert(mf0.maxFlow == 0);

    // source == sink throws
    bool sameThrew = false;
    try { NetworkOptimizer::edmondsKarp(clrs, 0, 0); } catch (const std::invalid_argument&) { sameThrew = true; }
    assert(sameThrew);

    // city_transit.txt loads and is connected (50 nodes)
    Graph city = Graph::loadFromFile("data/city_transit.txt");
    assert(city.getNumVertices() == 50);
    auto cityMst = NetworkOptimizer::computeKruskalMST(city);
    assert(cityMst.isConnected);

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
