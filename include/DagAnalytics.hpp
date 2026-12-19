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

    // Kosaraju's two-pass DFS: O(V + E). Directed graphs only.
    // Both passes use an explicit stack: recursion would overflow at V = 100,000.
    static SCCResult kosarajuSCC(const Graph& g) {
        if (!g.isDirected()) {
            throw std::logic_error("Kosaraju's SCC requires a directed graph.");
        }
        int V = g.getNumVertices();

        // Pass 1: DFS on g, record vertices in order of finishing time.
        // Stack holds {vertex, index of next neighbour to visit}.
        std::vector<int> order;
        order.reserve(V);
        std::vector<bool> visited(V, false);
        std::stack<std::pair<int, size_t>> st;
        for (int s = 0; s < V; ++s) {
            if (visited[s]) continue;
            visited[s] = true;
            st.push({s, 0});
            while (!st.empty()) {
                int u = st.top().first;
                size_t& next = st.top().second;
                const auto& nbrs = g.getNeighbors(u);
                if (next < nbrs.size()) {
                    int v = nbrs[next++].to;
                    if (!visited[v]) {
                        visited[v] = true;
                        st.push({v, 0});
                    }
                } else {
                    order.push_back(u);
                    st.pop();
                }
            }
        }

        // Transposed graph
        std::vector<std::vector<int>> rev(V);
        for (int u = 0; u < V; ++u) {
            for (const auto& edge : g.getNeighbors(u)) rev[edge.to].push_back(u);
        }

        // Pass 2: DFS on the transpose in reverse finishing order; each tree = one SCC.
        SCCResult res;
        res.componentId.assign(V, -1);
        std::stack<int> st2;
        for (int i = V - 1; i >= 0; --i) {
            int s = order[i];
            if (res.componentId[s] != -1) continue;
            int c = res.numComponents++;
            res.componentSizes.push_back(0);
            res.componentId[s] = c;
            st2.push(s);
            while (!st2.empty()) {
                int u = st2.top();
                st2.pop();
                res.componentSizes[c]++;
                for (int v : rev[u]) {
                    if (res.componentId[v] == -1) {
                        res.componentId[v] = c;
                        st2.push(v);
                    }
                }
            }
        }
        res.largestComponentSize = *std::max_element(res.componentSizes.begin(),
                                                     res.componentSizes.end());

        // Dead ends (out-degree 0) and sink SCCs (no edge leaving the component).
        std::vector<bool> hasExit(res.numComponents, false);
        for (int u = 0; u < V; ++u) {
            if (g.getNeighbors(u).empty()) res.deadEndStations.push_back(u);
            for (const auto& edge : g.getNeighbors(u)) {
                if (res.componentId[edge.to] != res.componentId[u]) {
                    hasExit[res.componentId[u]] = true;
                }
            }
        }
        if (res.numComponents > 1) {
            for (int u = 0; u < V; ++u) {
                if (!hasExit[res.componentId[u]]) res.trapStations.push_back(u);
            }
        }
        return res;
    }
};

#endif // DAG_ANALYTICS_HPP
