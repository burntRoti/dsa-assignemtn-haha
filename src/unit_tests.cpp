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

    // BFS on small path 0-1-2-3
    Graph path(4, false);
    path.addEdge(0, 1);
    path.addEdge(1, 2);
    path.addEdge(2, 3);
    auto [pDist, pBip] = path.bfsAndBipartiteCheck(0);
    assert(pDist[0] == 0 && pDist[1] == 1 && pDist[2] == 2 && pDist[3] == 3);
    assert(pBip && path.isBipartite());

    // even cycle is bipartite, odd cycle is not
    Graph evenCyc(4, false);
    evenCyc.addEdge(0, 1);
    evenCyc.addEdge(1, 2);
    evenCyc.addEdge(2, 3);
    evenCyc.addEdge(3, 0);
    assert(evenCyc.isBipartite());

    Graph oddCyc(3, false);
    oddCyc.addEdge(0, 1);
    oddCyc.addEdge(1, 2);
    oddCyc.addEdge(2, 0);
    assert(!oddCyc.isBipartite());

    // disconnected graph: component 0 is bipartite, component 1 is a triangle
    Graph disc(5, false);
    disc.addEdge(0, 1);
    disc.addEdge(2, 3);
    disc.addEdge(3, 4);
    disc.addEdge(4, 2);
    auto [dDist, dBip] = disc.bfsAndBipartiteCheck(0);
    assert(dDist[2] == -1 && dBip);
    assert(!disc.isBipartite());

    // isDense and toAdjacencyMatrix
    Graph tiny(3, false);
    tiny.addEdge(0, 1, 5.0);
    tiny.addEdge(0, 1, 2.0); // parallel edge, should keep 2.0
    tiny.addEdge(1, 2, 3.0);
    tiny.addEdge(0, 2, 4.0);
    assert(tiny.isDense()); // 4 > 9/4 = 2
    assert(!path.isDense()); // 3 <= 16/4 = 4
    auto mat = tiny.toAdjacencyMatrix();
    assert(mat[0][0] == 0.0 && mat[0][1] == 2.0 && mat[1][0] == 2.0);
    assert(mat[1][2] == 3.0 && mat[0][2] == 4.0);

    // Dijkstra on 6-hub network: dist(0->5) = 14.0, path = 0 2 1 3 4 5
    Graph city(6, false);
    city.addEdge(0, 1, 4.5, 50);
    city.addEdge(0, 2, 2.0, 40);
    city.addEdge(1, 2, 1.5, 30);
    city.addEdge(1, 3, 5.0, 45);
    city.addEdge(2, 3, 8.0, 60);
    city.addEdge(2, 4, 10.0, 35);
    city.addEdge(3, 4, 2.5, 50);
    city.addEdge(3, 5, 6.0, 40);
    city.addEdge(4, 5, 3.0, 55);
    auto dj = ShortestPathEngine::dijkstra(city, 0, 5);
    assert(std::abs(dj.distances[5] - 14.0) < 1e-6);
    assert(dj.statesPopped > 0);
    std::vector<int> expectedPath = {0, 2, 1, 3, 4, 5};
    assert(dj.reconstructPath(5) == expectedPath);
    assert(dj.reconstructPath(-1).empty());
    assert(dj.reconstructPath(99).empty());

    // unreachable vertex in Dijkstra
    auto djDisc = ShortestPathEngine::dijkstra(disc, 0);
    assert(djDisc.reconstructPath(2).empty());

    // Bellman-Ford negative edge (no cycle)
    Graph negEdge(3, true);
    negEdge.addEdge(0, 1, 4.0);
    negEdge.addEdge(0, 2, 5.0);
    negEdge.addEdge(1, 2, -2.0);
    auto bf1 = ShortestPathEngine::bellmanFord(negEdge, 0);
    assert(!bf1.hasNegativeCycle);
    assert(std::abs(bf1.distances[2] - 2.0) < 1e-6);

    // Bellman-Ford negative cycle
    Graph negCyc(3, true);
    negCyc.addEdge(0, 1, 1.0);
    negCyc.addEdge(1, 2, -3.0);
    negCyc.addEdge(2, 0, 1.0);
    auto bf2 = ShortestPathEngine::bellmanFord(negCyc, 0);
    assert(bf2.hasNegativeCycle);

    // A* distance matches Dijkstra on random geometric graph
    auto gg = ShortestPathEngine::generateGeometricGraph(50, 200, false, 42);
    auto cmp = ShortestPathEngine::compareDijkstraVsAStar(gg, 10, 7);
    assert(static_cast<int>(cmp.size()) == 10);
    for (const auto& q : cmp) {
        if (std::isfinite(q.dijkstraDistance)) {
            assert(std::abs(q.dijkstraDistance - q.aStarDistance) < 1e-6);
        } else {
            assert(!std::isfinite(q.aStarDistance));
        }
    }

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
