// ============================================================
// Module A: Core Graph Class & Traversal          OWNER: Member 1
// ============================================================
#ifndef GRAPH_HPP
#define GRAPH_HPP

#include <iostream>
#include <vector>
#include <queue>
#include <stack>
#include <limits>
#include <stdexcept>
#include <fstream>
#include <string>
#include <random>

struct Edge {
    int to;
    double weight;
    int capacity; // Used in Module C (Max Flow)
    Edge(int t, double w = 1.0, int cap = 0) : to(t), weight(w), capacity(cap) {}
};

class Graph {
private:
    int numVertices;
    bool directed;
    int numEdges = 0; // number of addEdge() calls
    std::vector<std::vector<Edge>> adjList;

public:
    explicit Graph(int vertices, bool isDirected = false)
        : numVertices(vertices), directed(isDirected) {
        if (vertices <= 0) {
            throw std::invalid_argument("Number of vertices must be positive.");
        }
        adjList.resize(vertices); // resize AFTER the check (negative size would crash)
    }

    int getNumVertices() const { return numVertices; }
    int getNumEdges() const { return numEdges; }
    bool isDirected() const { return directed; }

    const std::vector<Edge>& getNeighbors(int u) const {
        validateVertex(u);
        return adjList[u];
    }

    void validateVertex(int v) const {
        if (v < 0 || v >= numVertices) {
            throw std::out_of_range("Vertex index out of bounds: " + std::to_string(v));
        }
    }

    void addEdge(int u, int v, double weight = 1.0, int capacity = 0) {
        validateVertex(u);
        validateVertex(v);
        adjList[u].emplace_back(v, weight, capacity);
        if (!directed && u != v) {
            adjList[v].emplace_back(u, weight, capacity);
        }
        numEdges++;
    }

    // Load graph from standardized edge-list file:
    // Format: First line: <V> <E> <isDirected (0/1)>
    // Subsequent E lines: <u> <v> <weight> <capacity>
    static Graph loadFromFile(const std::string& filename) {
        std::ifstream infile(filename);
        if (!infile.is_open()) {
            throw std::runtime_error("Failed to open graph file: " + filename);
        }
        int V, E, dirFlag;
        if (!(infile >> V >> E >> dirFlag)) {
            throw std::runtime_error("Malformed header line in: " + filename);
        }
        Graph g(V, dirFlag == 1);
        int u, v, cap;
        double w;
        for (int i = 0; i < E; ++i) {
            if (!(infile >> u >> v >> w >> cap)) {
                throw std::runtime_error("Malformed edge entry at line " + std::to_string(i + 2));
            }
            g.addEdge(u, v, w, cap);
        }
        return g;
    }

    // Deterministic random graph generator (std::mt19937). Same seed => same graph.
    // Self-loops are skipped, so the final edge count can be slightly below E.
    static Graph generateRandom(int V, int E, bool directed, double maxWeight,
                                unsigned int seed = 42) {
        Graph g(V, directed);
        std::mt19937 rng(seed);
        std::uniform_int_distribution<int> vertDist(0, V - 1);
        std::uniform_real_distribution<double> weightDist(1.0, maxWeight);
        std::uniform_int_distribution<int> capDist(10, 100);
        for (int i = 0; i < E; ++i) {
            int u = vertDist(rng);
            int v = vertDist(rng);
            if (u != v) {
                g.addEdge(u, v, weightDist(rng), capDist(rng));
            }
        }
        return g;
    }

    // BFS Shortest Hop Distance & Bipartite Verification
    std::pair<std::vector<int>, bool> bfsAndBipartiteCheck(int startNode) const {
        validateVertex(startNode);
        std::vector<int> dist(numVertices, -1);
        std::vector<int> color(numVertices, -1);
        bool isBipartite = true;
        std::queue<int> q;

        dist[startNode] = 0;
        color[startNode] = 0;
        q.push(startNode);

        while (!q.empty()) {
            int u = q.front();
            q.pop();
            for (const auto& edge : adjList[u]) {
                int v = edge.to;
                if (dist[v] == -1) {
                    dist[v] = dist[u] + 1;
                    color[v] = 1 - color[u];
                    q.push(v);
                } else if (color[v] == color[u]) {
                    isBipartite = false;
                }
            }
        }
        return {dist, isBipartite};
    }

    // ---------------- Extensions: density, adjacency matrix, full bipartite check ----------------

    // True when the graph is dense: E > V^2 / 4
    bool isDense() const {
        long long v = numVertices;
        long long e = numEdges;
        return e > (v * v) / 4;
    }

    // Optional dense representation. matrix[u][v] = weight of edge u->v,
    // INF when there is no edge, 0 on the diagonal. Keep the smallest weight
    // if there are parallel edges.
    std::vector<std::vector<double>> toAdjacencyMatrix() const {
        const double INF = std::numeric_limits<double>::infinity();
        std::vector<std::vector<double>> mat(numVertices, std::vector<double>(numVertices, INF));

        for (int i = 0; i < numVertices; ++i) {
            mat[i][i] = 0.0;
        }
        for (int u = 0; u < numVertices; ++u) {
            for (const auto& edge : adjList[u]) {
                if (edge.weight < mat[u][edge.to]) {
                    mat[u][edge.to] = edge.weight;
                }
            }
        }
        return mat;
    }

    // Bipartite check over ALL components (bfsAndBipartiteCheck only checks
    // the component that contains startNode).
    bool isBipartite() const {
        std::vector<int> color(numVertices, -1);
        std::queue<int> q;

        for (int i = 0; i < numVertices; ++i) {
            if (color[i] != -1) continue;

            color[i] = 0;
            q.push(i);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (const auto& edge : adjList[u]) {
                    int v = edge.to;
                    if (color[v] == -1) {
                        color[v] = 1 - color[u];
                        q.push(v);
                    } else if (color[v] == color[u]) {
                        return false;
                    }
                }
            }
        }
        return true;
    }
};

#endif // GRAPH_HPP
