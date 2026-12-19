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

    // ---------------- Task 1: Edmonds-Karp Maximum Flow ----------------

    // Edmonds-Karp (BFS-based Ford-Fulkerson) on a residual capacity graph.
    // Uses Edge::capacity. Works for directed and undirected graphs
    // (an undirected edge already appears in both adjacency lists).
    // After the flow is maximal: BFS from source in the residual graph ->
    // sourceSide; every original edge u->v with sourceSide[u] && !sourceSide[v]
    // goes into minCutEdges.
    static MaxFlowResult edmondsKarp(const Graph& g, int source, int sink) {
        g.validateVertex(source);
        g.validateVertex(sink);
        if (source == sink) {
            throw std::invalid_argument("Source and sink must be different.");
        }

        int V = g.getNumVertices();
        struct ResEdge {
            int to;
            int rev;
            long long cap;
        };

        std::vector<std::vector<ResEdge>> adj(V);
        std::vector<std::pair<int, int>> origEdges;

        // build residual graph from every adjacency entry (works for both dir/undir)
        for (int u = 0; u < V; ++u) {
            for (const auto& edge : g.getNeighbors(u)) {
                int v = edge.to;
                int fwdIdx = static_cast<int>(adj[u].size());
                int revIdx = static_cast<int>(adj[v].size());
                adj[u].push_back({v, revIdx, static_cast<long long>(edge.capacity)});
                adj[v].push_back({u, fwdIdx, 0});
                origEdges.push_back({u, v});
            }
        }

        MaxFlowResult res;
        std::vector<int> parentV(V);
        std::vector<int> parentE(V);

        while (true) {
            parentV.assign(V, -1);
            parentV[source] = source;
            std::queue<int> q;
            q.push(source);

            while (!q.empty() && parentV[sink] == -1) {
                int u = q.front();
                q.pop();
                for (int i = 0; i < static_cast<int>(adj[u].size()); ++i) {
                    const auto& e = adj[u][i];
                    if (parentV[e.to] == -1 && e.cap > 0) {
                        parentV[e.to] = u;
                        parentE[e.to] = i;
                        if (e.to == sink) break;
                        q.push(e.to);
                    }
                }
            }

            if (parentV[sink] == -1) break; // no augmenting path left

            long long push = std::numeric_limits<long long>::max();
            for (int v = sink; v != source; v = parentV[v]) {
                int u = parentV[v];
                push = std::min(push, adj[u][parentE[v]].cap);
            }

            for (int v = sink; v != source; v = parentV[v]) {
                int u = parentV[v];
                int ei = parentE[v];
                int rev = adj[u][ei].rev;
                adj[u][ei].cap -= push;
                adj[v][rev].cap += push;
            }
            res.maxFlow += push;
        }

        // final BFS on residual graph for min-cut S side
        res.sourceSide.assign(V, false);
        std::queue<int> q;
        res.sourceSide[source] = true;
        q.push(source);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const auto& e : adj[u]) {
                if (!res.sourceSide[e.to] && e.cap > 0) {
                    res.sourceSide[e.to] = true;
                    q.push(e.to);
                }
            }
        }

        for (const auto& [u, v] : origEdges) {
            if (res.sourceSide[u] && !res.sourceSide[v]) {
                res.minCutEdges.push_back({u, v});
            }
        }
        return res;
    }
};

#endif // NETWORK_OPT_HPP
