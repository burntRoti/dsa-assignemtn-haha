// ============================================================
// main.cpp: CLI menu & automated benchmark runner   OWNER: Member 3
// ============================================================
// Usage:
//   graph_engine            -> interactive menu
//   graph_engine --bench    -> run Task 4 benchmarks and write data/benchmark_results.csv
//
// Functions from other members that are not merged yet throw
// "TODO(Member X)". The menu catches that and keeps running.

#include <iostream>
#include <chrono>
#include <random>
#include <iomanip>
#include <string>
#include "Graph.hpp"
#include "ShortestPath.hpp"
#include "NetworkOpt.hpp"
#include "DagAnalytics.hpp"

// Reference demo from the assignment (6 transit hubs + 50k benchmark)
void runReferenceDemo() {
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
    auto path = sp.reconstructPath(5);
    std::cout << "[Dijkstra] Shortest distance 0 -> 5: " << sp.distances[5] << " km | Path: ";
    for (size_t i = 0; i < path.size(); ++i) {
        std::cout << path[i] << (i + 1 < path.size() ? " -> " : "\n");
    }

    auto mst = NetworkOptimizer::computeKruskalMST(cityNet);
    std::cout << "[Kruskal MST] Total Fiber Backbone Cost: $" << mst.totalCost
              << "M | Connected: " << (mst.isConnected ? "Yes" : "No") << "\n\n";

    const int V_LARGE = 50000;
    const int E_LARGE = 250000;
    std::cout << "Generating synthetic benchmark graph (V=" << V_LARGE << ", E=" << E_LARGE << ")...\n";
    Graph largeGraph = Graph::generateRandom(V_LARGE, E_LARGE, false, 100.0);

    auto t1 = std::chrono::high_resolution_clock::now();
    auto largeSP = ShortestPathEngine::dijkstra(largeGraph, 0);
    auto t2 = std::chrono::high_resolution_clock::now();
    double dijkstraMs = std::chrono::duration<double, std::milli>(t2 - t1).count();

    auto t3 = std::chrono::high_resolution_clock::now();
    auto largeMST = NetworkOptimizer::computeKruskalMST(largeGraph);
    auto t4 = std::chrono::high_resolution_clock::now();
    double kruskalMs = std::chrono::duration<double, std::milli>(t4 - t3).count();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "[Benchmark] Dijkstra Execution Time : " << dijkstraMs << " ms\n";
    std::cout << "[Benchmark] Kruskal MST Execution Time: " << kruskalMs << " ms\n";
    std::cout.unsetf(std::ios::fixed);
}

// ---------------- TODO (Member 3) ----------------
// Each function below is one menu option. Fill them in.

void runModuleA_B() {
    // TODO(Member 3): ask for a file path (default data/city_transit.txt) and a source,
    // load with Graph::loadFromFile, print BFS hop distances, bipartite result,
    // Dijkstra + Bellman-Ford distances and one reconstructed path.
    std::cout << "TODO(Member 3): Module A/B menu option\n";
}

void runModuleC() {
    // TODO(Member 3): load data/city_transit.txt, print Kruskal MST cost,
    // then ask for S and T and print NetworkOptimizer::edmondsKarp(...) max flow + min-cut edges.
    std::cout << "TODO(Member 3): Module C menu option\n";
}

void runModuleD() {
    // TODO(Member 3): build/load a DIRECTED graph, print topological order (or "cycle"),
    // and DagAnalytics::kosarajuSCC(...) results (count, largest SCC, dead ends, traps).
    std::cout << "TODO(Member 3): Module D menu option\n";
}

void runAStarComparison() {
    // TODO(Member 3): gg = ShortestPathEngine::generateGeometricGraph(10000, 50000, false);
    // rows = ShortestPathEngine::compareDijkstraVsAStar(gg, 20);
    // print a table: source, target, distance, pops (D vs A*), micros (D vs A*), plus averages.
    std::cout << "TODO(Member 3): A* vs Dijkstra menu option\n";
}

void runBenchmarks() {
    // TODO(Member 3): Task 4.
    // For V in {1000, 5000, 10000, 50000, 100000}
    //   for density in {sparse: E = 3V, dense: E = 20V}
    //     generate graph(s) with Graph::generateRandom(V, E, directed, 100.0, seed)
    //     time each algorithm with std::chrono, write one CSV row per run.
    // Output file: data/benchmark_results.csv with EXACTLY this header:
    //   algorithm,V,E,density,time_ms
    // algorithm names: BFS, Dijkstra, BellmanFord, Kruskal, EdmondsKarp, TopoSort, Kosaraju, AStar
    std::cout << "TODO(Member 3): benchmark runner\n";
}

int main(int argc, char* argv[]) {
    std::cout << "=== Smart City Graph Analytics Engine (C++17) ===\n\n";

    if (argc > 1 && std::string(argv[1]) == "--bench") {
        runBenchmarks();
        return 0;
    }

    while (true) {
        std::cout << "\n1. Reference demo (Dijkstra + Kruskal)\n"
                  << "2. Module A/B: BFS, bipartite, Dijkstra, Bellman-Ford\n"
                  << "3. Module C: Kruskal MST + Edmonds-Karp max flow\n"
                  << "4. Module D: Topological sort + Kosaraju SCC\n"
                  << "5. Task 3: A* vs Dijkstra (20 queries)\n"
                  << "6. Task 4: Run benchmarks -> data/benchmark_results.csv\n"
                  << "0. Exit\n"
                  << "Choice: ";
        int choice;
        if (!(std::cin >> choice) || choice == 0) break;

        try {
            switch (choice) {
                case 1: runReferenceDemo(); break;
                case 2: runModuleA_B(); break;
                case 3: runModuleC(); break;
                case 4: runModuleD(); break;
                case 5: runAStarComparison(); break;
                case 6: runBenchmarks(); break;
                default: std::cout << "Invalid choice\n";
            }
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}
