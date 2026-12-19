// ============================================================
// main.cpp: CLI menu & automated benchmark runner   OWNER: Member 3
// ============================================================
// Usage (run from the repo root so data/ paths resolve):
//   graph_engine            -> interactive menu
//   graph_engine --bench    -> run Task 4 benchmarks and write data/benchmark_results.csv
//
// Functions from other members that are not merged yet throw
// "TODO(Member X)". Each section catches that and keeps running.

#include <iostream>
#include <chrono>
#include <random>
#include <iomanip>
#include <string>
#include <fstream>
#include <limits>
#include <sstream>
#include <cmath>
#include <algorithm>
#include "Graph.hpp"
#include "ShortestPath.hpp"
#include "NetworkOpt.hpp"
#include "DagAnalytics.hpp"

const std::string DEFAULT_FILE = "data/city_transit.txt";

// ---------------- small output / input helpers ----------------

void printHeader(const std::string& title) {
    std::string line(title.size() + 4, '=');
    std::cout << "\n+" << line << "+\n|  " << title << "  |\n+" << line << "+\n";
}

void printSub(const std::string& title) {
    std::cout << "\n-- " << title << " " << std::string(50 - std::min<size_t>(title.size(), 48), '-') << "\n";
}

void printRule(int width) { std::cout << "  " << std::string(width, '-') << "\n"; }

// Runs f and prints the error instead of aborting the whole menu option.
template <typename F>
void safely(F f) {
    try {
        f();
    } catch (const std::exception& e) {
        std::cout << "  [unavailable] " << e.what() << "\n";
    }
}

std::string fmtDist(double d) {
    if (d == std::numeric_limits<double>::infinity()) return "INF";
    std::ostringstream os;
    os << std::fixed << std::setprecision(2) << d;
    return os.str();
}

std::string askLine(const std::string& prompt, const std::string& def) {
    std::cout << prompt << " [" << def << "]: ";
    std::string s;
    std::getline(std::cin, s);
    s.erase(0, s.find_first_not_of(" \t\r"));
    s.erase(s.find_last_not_of(" \t\r") + 1);
    return s.empty() ? def : s;
}

int askInt(const std::string& prompt, int def) {
    std::string s = askLine(prompt, std::to_string(def));
    try {
        return std::stoi(s);
    } catch (const std::exception&) {
        return def;
    }
}

void printPath(const std::vector<int>& path) {
    if (path.empty()) {
        std::cout << "unreachable";
        return;
    }
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i] << (i + 1 < path.size() ? " -> " : "");
    }
}

void printGraphSummary(const Graph& g) {
    std::cout << "  Vertices: " << g.getNumVertices() << "   Edges: " << g.getNumEdges()
              << "   Type: " << (g.isDirected() ? "directed" : "undirected") << "   Dense: ";
    try {
        std::cout << (g.isDense() ? "yes" : "no") << "\n";
    } catch (const std::exception&) {
        std::cout << "n/a\n";
    }
}

template <typename F>
double timeMs(F f) {
    auto t1 = std::chrono::high_resolution_clock::now();
    f();
    auto t2 = std::chrono::high_resolution_clock::now();
    return std::chrono::duration<double, std::milli>(t2 - t1).count();
}

// ---------------- menu options ----------------

// Reference demo from the assignment (6 transit hubs + 50k benchmark)
void runReferenceDemo() {
    printHeader("Reference Demo: 6 Transit Hubs");
    Graph cityNet(6, false);
    cityNet.addEdge(0, 1, 4.5, 50);
    cityNet.addEdge(0, 2, 2.0, 40);
    cityNet.addEdge(1, 2, 1.5, 30);
    cityNet.addEdge(1, 3, 5.0, 45);
    cityNet.addEdge(2, 3, 8.0, 60);
    cityNet.addEdge(2, 4, 10.0, 35);
    cityNet.addEdge(3, 4, 2.5, 50);
    cityNet.addEdge(3, 5, 6.0, 40);
    cityNet.addEdge(4, 5, 3.0, 55);

    auto sp = ShortestPathEngine::dijkstra(cityNet, 0);
    std::cout << "  [Dijkstra]    Shortest distance 0 -> 5: " << fmtDist(sp.distances[5]) << " km | Path: ";
    printPath(sp.reconstructPath(5));
    std::cout << "\n";

    auto mst = NetworkOptimizer::computeKruskalMST(cityNet);
    std::cout << "  [Kruskal MST] Total Fiber Backbone Cost: $" << fmtDist(mst.totalCost)
              << "M | Connected: " << (mst.isConnected ? "Yes" : "No") << "\n";

    const int V_LARGE = 50000;
    const int E_LARGE = 250000;
    printSub("Large-scale benchmark (V=50,000, E=250,000)");
    Graph largeGraph = Graph::generateRandom(V_LARGE, E_LARGE, false, 100.0);
    double dijkstraMs = timeMs([&] { ShortestPathEngine::dijkstra(largeGraph, 0); });
    double kruskalMs = timeMs([&] { NetworkOptimizer::computeKruskalMST(largeGraph); });
    std::cout << std::fixed << std::setprecision(2)
              << "  [Benchmark] Dijkstra    : " << std::setw(10) << dijkstraMs << " ms\n"
              << "  [Benchmark] Kruskal MST : " << std::setw(10) << kruskalMs << " ms\n";
    std::cout.unsetf(std::ios::fixed);
}

void runModuleA_B() {
    printHeader("Module A/B: BFS, Bipartite, Dijkstra, Bellman-Ford");
    Graph g = Graph::loadFromFile(askLine("Graph file", DEFAULT_FILE));
    printGraphSummary(g);
    int V = g.getNumVertices();
    int src = askInt("Source vertex", 0);
    int dst = askInt("Target vertex", V - 1);
    g.validateVertex(src);
    g.validateVertex(dst);

    auto bfs = g.bfsAndBipartiteCheck(src);
    auto dij = ShortestPathEngine::dijkstra(g, src);
    auto bf = ShortestPathEngine::bellmanFord(g, src);

    printSub("Distances from vertex " + std::to_string(src));
    std::cout << "  " << std::left << std::setw(8) << "Vertex" << std::right << std::setw(10) << "BFS hops"
              << std::setw(14) << "Dijkstra" << std::setw(16) << "Bellman-Ford" << "\n";
    printRule(48);
    int shown = std::min(V, 50); // keep the table readable on big graphs
    for (int v = 0; v < shown; ++v) {
        std::cout << "  " << std::left << std::setw(8) << v << std::right << std::setw(10)
                  << (bfs.first[v] < 0 ? std::string("-") : std::to_string(bfs.first[v]))
                  << std::setw(14) << fmtDist(dij.distances[v])
                  << std::setw(16) << (bf.hasNegativeCycle ? std::string("neg cycle") : fmtDist(bf.distances[v]))
                  << "\n";
    }
    if (shown < V) std::cout << "  ... " << (V - shown) << " more vertices not shown\n";

    printSub("Summary");
    std::cout << "  Bipartite (start component)  : " << (bfs.second ? "Yes" : "No") << "\n";
    std::cout << "  Bipartite (whole graph)      : ";
    safely([&] { std::cout << (g.isBipartite() ? "Yes" : "No") << "\n"; });
    std::cout << "  Negative cycle               : " << (bf.hasNegativeCycle ? "Yes" : "No") << "\n";
    std::cout << "  Shortest path " << src << " -> " << dst << " (" << fmtDist(dij.distances[dst]) << "): ";
    printPath(dij.reconstructPath(dst));
    std::cout << "\n";
}

void runModuleC() {
    printHeader("Module C: Kruskal MST + Edmonds-Karp Max Flow");
    Graph g = Graph::loadFromFile(askLine("Graph file", DEFAULT_FILE));
    printGraphSummary(g);
    int V = g.getNumVertices();

    printSub("Kruskal MST (fiber backbone)");
    safely([&] {
        auto mst = NetworkOptimizer::computeKruskalMST(g);
        std::cout << "  " << std::left << std::setw(6) << "#" << std::setw(14) << "Edge" << std::right
                  << std::setw(10) << "Cost" << "\n";
        printRule(30);
        int i = 1;
        for (const auto& e : mst.mstEdges) {
            std::cout << "  " << std::left << std::setw(6) << i++
                      << std::setw(14) << (std::to_string(e.u) + " - " + std::to_string(e.v))
                      << std::right << std::setw(10) << fmtDist(e.weight) << "\n";
        }
        printRule(30);
        std::cout << "  Total cost: " << fmtDist(mst.totalCost) << "   Connected: "
                  << (mst.isConnected ? "Yes" : "No") << "\n";
    });

    printSub("Edmonds-Karp max flow (peak rush hour)");
    int s = askInt("Source station S", 0);
    int t = askInt("Sink station T", V - 1);
    safely([&] {
        auto flow = NetworkOptimizer::edmondsKarp(g, s, t);
        std::cout << "  Max passenger throughput " << s << " -> " << t << " : " << flow.maxFlow << "\n";
        std::cout << "  Bottleneck edges (min cut): " << flow.minCutEdges.size() << "\n";
        printRule(30);
        for (const auto& [u, v] : flow.minCutEdges) {
            int cap = 0;
            for (const auto& e : g.getNeighbors(u)) {
                if (e.to == v) cap += e.capacity;
            }
            std::cout << "  " << std::left << std::setw(14) << (std::to_string(u) + " -> " + std::to_string(v))
                      << "capacity " << cap << "\n";
        }
    });
}

void runModuleD() {
    printHeader("Module D: Topological Sort + Kosaraju SCC");

    // Maintenance tasks: an edge a -> b means "a must finish before b".
    printSub("Kahn's topological sort: transit maintenance schedule");
    const std::vector<std::string> tasks = {"Inspect track", "Order parts", "Replace rails",
                                            "Test signals", "Safety audit", "Reopen line"};
    Graph dag(6, true);
    dag.addEdge(0, 2);
    dag.addEdge(1, 2);
    dag.addEdge(2, 3);
    dag.addEdge(2, 4);
    dag.addEdge(3, 5);
    dag.addEdge(4, 5);
    auto order = DagAnalytics::topologicalSort(dag);
    for (size_t i = 0; i < order.size(); ++i) {
        std::cout << "  Step " << (i + 1) << ": " << tasks[order[i]] << " (task " << order[i] << ")\n";
    }

    // One-way road network: {0,1,2} loop, {3,4} loop, 5 is a dead end.
    printSub("Kosaraju's SCC: one-way road network");
    std::string file = askLine("Directed graph file (or 'demo')", "demo");
    Graph roads(6, true);
    if (file == "demo") {
        roads.addEdge(0, 1);
        roads.addEdge(1, 2);
        roads.addEdge(2, 0);
        roads.addEdge(2, 3);
        roads.addEdge(3, 4);
        roads.addEdge(4, 3);
        roads.addEdge(4, 5);
    } else {
        roads = Graph::loadFromFile(file);
    }
    printGraphSummary(roads);

    auto topo = DagAnalytics::topologicalSort(roads);
    std::cout << "  Topological order   : " << (topo.empty() ? "none (cycle detected)" : "exists (graph is a DAG)")
              << "\n";

    auto scc = DagAnalytics::kosarajuSCC(roads);
    std::cout << "  Number of SCCs      : " << scc.numComponents << "\n";
    std::cout << "  Largest SCC size    : " << scc.largestComponentSize << "\n";
    std::cout << "  Strongly connected  : " << (scc.numComponents == 1 ? "Yes" : "No") << "\n";

    if (roads.getNumVertices() <= 50) {
        std::vector<std::vector<int>> members(scc.numComponents);
        for (int v = 0; v < roads.getNumVertices(); ++v) members[scc.componentId[v]].push_back(v);
        std::cout << "\n  " << std::left << std::setw(6) << "SCC" << std::setw(7) << "Size" << "Stations\n";
        printRule(40);
        for (int c = 0; c < scc.numComponents; ++c) {
            std::cout << "  " << std::left << std::setw(6) << c << std::setw(7) << scc.componentSizes[c] << "{ ";
            for (int v : members[c]) std::cout << v << " ";
            std::cout << "}\n";
        }
        std::cout << std::right;
    }

    auto printList = [](const std::vector<int>& xs) {
        if (xs.empty()) std::cout << "none";
        for (size_t i = 0; i < xs.size() && i < 20; ++i) std::cout << xs[i] << " ";
        if (xs.size() > 20) std::cout << "... (" << xs.size() << " total)";
        std::cout << "\n";
    };
    std::cout << "\n  Dead-end stations (no exit road)      : ";
    printList(scc.deadEndStations);
    std::cout << "  Trap stations (can enter, never leave): ";
    printList(scc.trapStations);
}

void runAStarComparison() {
    printHeader("Task 3: A* vs Dijkstra (20 random queries)");
    const int V = 10000, E = 50000;
    std::cout << "  Geometric graph: V=" << V << ", E=" << E << ", Euclidean heuristic\n";
    auto gg = ShortestPathEngine::generateGeometricGraph(V, E, false);
    auto rows = ShortestPathEngine::compareDijkstraVsAStar(gg, 20);

    std::cout << "\n  " << std::setw(3) << "#" << std::setw(7) << "Src" << std::setw(7) << "Dst"
              << std::setw(11) << "Distance" << std::setw(11) << "D pops" << std::setw(11) << "A* pops"
              << std::setw(11) << "D us" << std::setw(11) << "A* us" << std::setw(8) << "Match" << "\n";
    printRule(80);
    double sumDP = 0, sumAP = 0, sumDT = 0, sumAT = 0;
    int i = 1;
    std::cout << std::fixed << std::setprecision(1);
    for (const auto& r : rows) {
        bool match = std::abs(r.dijkstraDistance - r.aStarDistance) < 1e-6 ||
                     (std::isinf(r.dijkstraDistance) && std::isinf(r.aStarDistance));
        std::cout << "  " << std::setw(3) << i++ << std::setw(7) << r.source << std::setw(7) << r.target
                  << std::setw(11) << fmtDist(r.dijkstraDistance) << std::setw(11) << r.dijkstraPops
                  << std::setw(11) << r.aStarPops << std::setw(11) << r.dijkstraMicros
                  << std::setw(11) << r.aStarMicros << std::setw(8) << (match ? "yes" : "NO") << "\n";
        sumDP += static_cast<double>(r.dijkstraPops);
        sumAP += static_cast<double>(r.aStarPops);
        sumDT += r.dijkstraMicros;
        sumAT += r.aStarMicros;
    }
    printRule(80);
    double n = rows.empty() ? 1.0 : static_cast<double>(rows.size());
    std::cout << "  Average pops   : Dijkstra " << sumDP / n << "  |  A* " << sumAP / n
              << "  ->  A* pops " << (sumDP > 0 ? 100.0 * sumAP / sumDP : 0.0) << "% of Dijkstra\n";
    std::cout << "  Average time us: Dijkstra " << sumDT / n << "  |  A* " << sumAT / n
              << "  ->  speedup x" << (sumAT > 0 ? sumDT / sumAT : 0.0) << "\n";
    std::cout.unsetf(std::ios::fixed);
}

void runBenchmarks() {
    printHeader("Task 4: Empirical Scaling Benchmarks");
    const std::string csvPath = "data/benchmark_results.csv";
    std::ofstream csv(csvPath);
    if (!csv.is_open()) {
        throw std::runtime_error("Cannot write " + csvPath + " (run from the repo root)");
    }
    csv << "algorithm,V,E,density,time_ms\n";

    // shortcut: Edmonds-Karp is O(VE^2), so it only runs up to this V; raise it if you have time to wait.
    const int SLOW_LIMIT = 10000;
    const std::vector<int> scales = {1000, 5000, 10000, 50000, 100000};

    std::cout << "  " << std::left << std::setw(13) << "Algorithm" << std::right << std::setw(9) << "V"
              << std::setw(11) << "E" << std::setw(9) << "Density" << std::setw(14) << "Time (ms)" << "\n";
    printRule(56);

    for (int V : scales) {
        for (int mult : {3, 20}) {
            const std::string density = (mult == 3) ? "sparse" : "dense";
            const int E = mult * V;
            Graph und = Graph::generateRandom(V, E, false, 100.0, 42);
            Graph dir = Graph::generateRandom(V, E, true, 100.0, 42);

            auto run = [&](const std::string& name, const Graph& g, bool slow, auto f) {
                std::cout << "  " << std::left << std::setw(13) << name << std::right << std::setw(9) << V
                          << std::setw(11) << g.getNumEdges() << std::setw(9) << density << std::setw(14);
                if (slow && V > SLOW_LIMIT) {
                    std::cout << "skipped" << "\n";
                    return;
                }
                try {
                    double ms = timeMs(f);
                    std::cout << std::fixed << std::setprecision(3) << ms << "\n";
                    std::cout.unsetf(std::ios::fixed);
                    csv << name << "," << V << "," << g.getNumEdges() << "," << density << ","
                        << std::fixed << std::setprecision(3) << ms << "\n";
                } catch (const std::exception&) {
                    std::cout << "not impl." << "\n";
                }
            };

            run("BFS", und, false, [&] { und.bfsAndBipartiteCheck(0); });
            run("Dijkstra", und, false, [&] { ShortestPathEngine::dijkstra(und, 0); });
            run("BellmanFord", und, false, [&] { ShortestPathEngine::bellmanFord(und, 0); });
            run("Kruskal", und, false, [&] { NetworkOptimizer::computeKruskalMST(und); });
            run("EdmondsKarp", und, true, [&] { NetworkOptimizer::edmondsKarp(und, 0, V - 1); });
            run("TopoSort", dir, false, [&] { DagAnalytics::topologicalSort(dir); });
            run("Kosaraju", dir, false, [&] { DagAnalytics::kosarajuSCC(dir); });
            try {
                auto gg = ShortestPathEngine::generateGeometricGraph(V, E, false, 42);
                run("AStar", gg.graph, false, [&] { ShortestPathEngine::aStar(gg.graph, gg.coords, 0, V - 1); });
            } catch (const std::exception&) {
                std::cout << "  " << std::left << std::setw(13) << "AStar" << std::right << std::setw(43)
                          << "not impl." << "\n";
            }
        }
        printRule(56);
    }
    std::cout << "  Results written to " << csvPath << "\n";
    std::cout << "  (skipped = Edmonds-Karp is O(VE^2), only run up to V=" << SLOW_LIMIT
              << "; not impl. = waiting on another member's branch)\n";
}

int main(int argc, char* argv[]) {
    std::cout << "\n  ==================================================\n"
              << "     Smart City Graph Analytics Engine  (C++17)\n"
              << "  ==================================================\n";

    if (argc > 1 && std::string(argv[1]) == "--bench") {
        try {
            runBenchmarks();
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
            return 1;
        }
        return 0;
    }

    while (true) {
        std::cout << "\n  1. Reference demo (Dijkstra + Kruskal)\n"
                  << "  2. Module A/B: BFS, bipartite, Dijkstra, Bellman-Ford\n"
                  << "  3. Module C: Kruskal MST + Edmonds-Karp max flow\n"
                  << "  4. Module D: Topological sort + Kosaraju SCC\n"
                  << "  5. Task 3: A* vs Dijkstra (20 queries)\n"
                  << "  6. Task 4: Run benchmarks -> data/benchmark_results.csv\n"
                  << "  0. Exit\n"
                  << "  Choice: ";
        int choice;
        if (!(std::cin >> choice) || choice == 0) break;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        try {
            switch (choice) {
                case 1: runReferenceDemo(); break;
                case 2: runModuleA_B(); break;
                case 3: runModuleC(); break;
                case 4: runModuleD(); break;
                case 5: runAStarComparison(); break;
                case 6: runBenchmarks(); break;
                default: std::cout << "  Invalid choice\n";
            }
        } catch (const std::exception& e) {
            std::cout << "  Error: " << e.what() << "\n";
        }
    }
    return 0;
}
