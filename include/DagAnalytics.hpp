// ============================================================
// Module D: Topological Sort & Kosaraju's SCC      OWNER: Member 3
// ============================================================
#ifndef DAG_ANALYTICS_HPP
#define DAG_ANALYTICS_HPP

#include "Graph.hpp"
#include <algorithm>

// Task 2: result of Kosaraju
struct SCCResult {
    int numComponents = 0;
    std::vector<int> componentId;    // componentId[v] = which SCC vertex v belongs to
    std::vector<int> componentSizes; // componentSizes[c] = number of vertices in SCC c
    int largestComponentSize = 0;
    std::vector<int> deadEndStations; // vertices with no outgoing edge at all
    std::vector<int> trapStations;    // vertices in a "sink" SCC: once you enter it you can
                                      // never leave (only when numComponents > 1)
};

class DagAnalytics {
public:
    // Kahn's Algorithm: O(V + E). Returns empty vector if a cycle exists.
    static std::vector<int> topologicalSort(const Graph& g) {
        if (!g.isDirected()) {
            throw std::logic_error("Topological sort requires a directed graph.");
        }
        int V = g.getNumVertices();
        std::vector<int> inDegree(V, 0);
        for (int u = 0; u < V; ++u) {
            for (const auto& edge : g.getNeighbors(u)) {
                inDegree[edge.to]++;
            }
        }
        std::queue<int> q;
        for (int i = 0; i < V; ++i) {
            if (inDegree[i] == 0) q.push(i);
        }
        std::vector<int> topoOrder;
        topoOrder.reserve(V);
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            topoOrder.push_back(u);
            for (const auto& edge : g.getNeighbors(u)) {
                if (--inDegree[edge.to] == 0) {
                    q.push(edge.to);
                }
            }
        }
        if (static_cast<int>(topoOrder.size()) != V) {
            return {}; // Cycle detected: no valid topological ordering
        }
        return topoOrder;
    }

    // ---------------- TODO (Member 3): Task 2 ----------------

    // Kosaraju's two-pass DFS. Directed graphs only (throw std::logic_error otherwise).
    // IMPORTANT: use an ITERATIVE DFS (std::stack), recursion will overflow at V = 100,000.
    static SCCResult kosarajuSCC(const Graph& g) {
        (void)g;
        throw std::logic_error("TODO(Member 3): kosarajuSCC() not implemented");
    }
};

#endif // DAG_ANALYTICS_HPP
