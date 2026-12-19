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
