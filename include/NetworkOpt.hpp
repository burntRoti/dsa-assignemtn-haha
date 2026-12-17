// ============================================================
// Module C: DSU, Kruskal's MST & Max Flow          OWNER: Member 2
// ============================================================
#ifndef NETWORK_OPT_HPP
#define NETWORK_OPT_HPP

#include "Graph.hpp"
#include <algorithm>
#include <numeric>
#include <utility>

class DisjointSetUnion {
private:
    std::vector<int> parent;
    std::vector<int> rank;
    int components;

public:
    explicit DisjointSetUnion(int n) : parent(n), rank(n, 0), components(n) {
        std::iota(parent.begin(), parent.end(), 0);
    }

    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]); // Path compression
        }
        return parent[x];
    }

    bool unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX == rootY) return false;

        // Union by rank
        if (rank[rootX] < rank[rootY]) {
            parent[rootX] = rootY;
        } else if (rank[rootX] > rank[rootY]) {
            parent[rootY] = rootX;
        } else {
            parent[rootY] = rootX;
            rank[rootX]++;
        }
        components--;
        return true;
    }

    int getComponentCount() const { return components; }
};

struct WeightedEdge {
    int u, v;
    double weight;
    bool operator<(const WeightedEdge& other) const {
        return weight < other.weight;
    }
};

struct MSTResult {
    double totalCost = 0.0;
    std::vector<WeightedEdge> mstEdges;
    bool isConnected = false;
};

// Task 1: result of Edmonds-Karp
struct MaxFlowResult {
    long long maxFlow = 0;
    std::vector<bool> sourceSide;                 // sourceSide[v] = reachable from S in the final residual graph
    std::vector<std::pair<int, int>> minCutEdges; // bottleneck edges (u, v): u on S side, v on T side
};

class NetworkOptimizer {
public:
    // Kruskal's Algorithm: O(E log E)
    static MSTResult computeKruskalMST(const Graph& g) {
        if (g.isDirected()) {
            throw std::logic_error("Kruskal's MST requires an undirected graph.");
        }
        int V = g.getNumVertices();
        std::vector<WeightedEdge> allEdges;
        for (int u = 0; u < V; ++u) {
            for (const auto& edge : g.getNeighbors(u)) {
                if (u < edge.to) { // Avoid duplicate undirected edges
                    allEdges.push_back({u, edge.to, edge.weight});
                }
            }
        }
        std::sort(allEdges.begin(), allEdges.end());

        DisjointSetUnion dsu(V);
        MSTResult result;
        for (const auto& edge : allEdges) {
            if (dsu.unite(edge.u, edge.v)) {
                result.mstEdges.push_back(edge);
                result.totalCost += edge.weight;
                if (static_cast<int>(result.mstEdges.size()) == V - 1) break;
            }
        }
        result.isConnected = (dsu.getComponentCount() == 1);
        return result;
    }

    // ---------------- TODO (Member 2): Task 1 ----------------

    // Edmonds-Karp (BFS-based Ford-Fulkerson) on a residual capacity graph.
    // Uses Edge::capacity. Works for directed and undirected graphs
    // (an undirected edge already appears in both adjacency lists).
    // After the flow is maximal: BFS from source in the residual graph ->
    // sourceSide; every original edge u->v with sourceSide[u] && !sourceSide[v]
    // goes into minCutEdges.
    static MaxFlowResult edmondsKarp(const Graph& g, int source, int sink) {
        (void)g; (void)source; (void)sink;
        throw std::logic_error("TODO(Member 2): edmondsKarp() not implemented");
    }
};

#endif // NETWORK_OPT_HPP
