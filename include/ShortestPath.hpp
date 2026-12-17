// ============================================================
// Module B: Shortest Path, Negative Cycles & A*    OWNER: Member 1
// ============================================================
#ifndef SHORTEST_PATH_HPP
#define SHORTEST_PATH_HPP

#include "Graph.hpp"
#include <algorithm>
#include <cmath>
#include <functional>

struct PathResult {
    std::vector<double> distances;
    std::vector<int> parent;
    bool hasNegativeCycle = false;
    long long statesPopped = 0; // Task 3: number of priority-queue pops

    std::vector<int> reconstructPath(int target) const {
        std::vector<int> path;
        if (hasNegativeCycle || distances[target] == std::numeric_limits<double>::infinity()) {
            return path; // Empty path indicates unreachable or invalid
        }
        for (int curr = target; curr != -1; curr = parent[curr]) {
            path.push_back(curr);
        }
        std::reverse(path.begin(), path.end());
        return path;
    }
};

// Task 3: 2D coordinates for every vertex
struct Point {
    double x;
    double y;
};

// Task 3: a graph whose vertices have coordinates
struct GeometricGraph {
    Graph graph;
    std::vector<Point> coords;
};

// Task 3: result of ONE random query, Dijkstra vs A*
struct QueryComparison {
    int source;
    int target;
    double dijkstraDistance;
    double aStarDistance;       // must equal dijkstraDistance
    long long dijkstraPops;
    long long aStarPops;
    double dijkstraMicros;
    double aStarMicros;
};

class ShortestPathEngine {
public:
    // Dijkstra's Algorithm: O((V + E) log V) using Min-Heap
    // target = -1 -> compute all distances (reference behaviour)
    // target >= 0 -> TODO(Member 1): stop as soon as target is popped (needed for fair A* comparison)
    static PathResult dijkstra(const Graph& g, int source, int target = -1) {
        g.validateVertex(source);
        (void)target; // TODO(Member 1): remove this line once early exit is implemented
        int V = g.getNumVertices();
        const double INF = std::numeric_limits<double>::infinity();
        PathResult res;
        res.distances.assign(V, INF);
        res.parent.assign(V, -1);
        res.distances[source] = 0.0;

        using State = std::pair<double, int>; // {distance, vertex}
        std::priority_queue<State, std::vector<State>, std::greater<State>> pq;
        pq.emplace(0.0, source);

        while (!pq.empty()) {
            auto [d, u] = pq.top();
            pq.pop();
            // TODO(Member 1): count pops in res.statesPopped
            // Lazy deletion check: skip stale priority queue entries
            if (d > res.distances[u]) continue;
            for (const auto& edge : g.getNeighbors(u)) {
                if (edge.weight < 0.0) {
                    throw std::logic_error("Dijkstra cannot handle negative edge weights.");
                }
                int v = edge.to;
                if (res.distances[u] + edge.weight < res.distances[v]) {
                    res.distances[v] = res.distances[u] + edge.weight;
                    res.parent[v] = u;
                    pq.emplace(res.distances[v], v);
                }
            }
        }
        return res;
    }

    // Bellman-Ford Algorithm: O(V * E) with Negative Cycle Detection
    static PathResult bellmanFord(const Graph& g, int source) {
        g.validateVertex(source);
        int V = g.getNumVertices();
        const double INF = std::numeric_limits<double>::infinity();
        PathResult res;
        res.distances.assign(V, INF);
        res.parent.assign(V, -1);
        res.distances[source] = 0.0;

        // Relax all edges V - 1 times
        for (int iter = 0; iter < V - 1; ++iter) {
            bool updated = false;
            for (int u = 0; u < V; ++u) {
                if (res.distances[u] == INF) continue;
                for (const auto& edge : g.getNeighbors(u)) {
                    int v = edge.to;
                    if (res.distances[u] + edge.weight < res.distances[v]) {
                        res.distances[v] = res.distances[u] + edge.weight;
                        res.parent[v] = u;
                        updated = true;
                    }
                }
            }
            if (!updated) break; // Early termination optimization
        }

        // V-th iteration to detect reachable negative-weight cycles
        for (int u = 0; u < V; ++u) {
            if (res.distances[u] == INF) continue;
            for (const auto& edge : g.getNeighbors(u)) {
                if (res.distances[u] + edge.weight < res.distances[edge.to]) {
                    res.hasNegativeCycle = true;
                    return res;
                }
            }
        }
        return res;
    }

    // ---------------- TODO (Member 1): Task 3 ----------------

    // A* Search from source to target using Euclidean distance as heuristic.
    // Must count pops in statesPopped. Stop when target is popped.
    static PathResult aStar(const Graph& g, const std::vector<Point>& coords,
                            int source, int target) {
        (void)g; (void)coords; (void)source; (void)target;
        throw std::logic_error("TODO(Member 1): aStar() not implemented");
    }

    // Build a random graph where every vertex has (x, y) in [0, 1000] x [0, 1000]
    // and every edge weight is >= the Euclidean distance between its endpoints
    // (otherwise the heuristic is NOT admissible). Use std::mt19937(seed).
    static GeometricGraph generateGeometricGraph(int V, int E, bool directed,
                                                 unsigned int seed = 42) {
        (void)V; (void)E; (void)directed; (void)seed;
        throw std::logic_error("TODO(Member 1): generateGeometricGraph() not implemented");
    }

    // Run numQueries random (source, target) pairs (std::mt19937(seed)).
    // For each: run dijkstra(g, s, t) and aStar(g, coords, s, t), time each in
    // microseconds with std::chrono, record pops and distances.
    static std::vector<QueryComparison> compareDijkstraVsAStar(const GeometricGraph& gg,
                                                               int numQueries = 20,
                                                               unsigned int seed = 7) {
        (void)gg; (void)numQueries; (void)seed;
        throw std::logic_error("TODO(Member 1): compareDijkstraVsAStar() not implemented");
    }
};

#endif // SHORTEST_PATH_HPP
