# Team Guide — Assignment 3 (Graph Analytics Engine)

Read this once fully before you start. It takes 10 minutes.

## TL;DR

| | Member 1 | Member 2 | Member 3 |
|---|---|---|---|
| **Your branch** | `member1-shortest-paths` | `member2-network-flow` | `member3-dag-cli-bench` |
| **Your files** | `include/Graph.hpp`<br>`include/ShortestPath.hpp` | `include/NetworkOpt.hpp`<br>`data/city_transit.txt`<br>`scripts/plot_benchmarks.py`<br>`README.md` | `include/DagAnalytics.hpp`<br>`src/main.cpp` |
| **Main work** | Module A + B, **Task 3 (A\*)** | Module C, **Task 1 (Max Flow)**, dataset, plots | Module D, **Task 2 (Kosaraju)**, CLI menu, **Task 4 benchmark runner** |
| **Tests** | `testModuleAB()` in `src/unit_tests.cpp` | `testModuleC()` in `src/unit_tests.cpp` | `testModuleD()` in `src/unit_tests.cpp` |
| **Report section** | Module A, B, Task 3 | Module C, Task 1 + **assemble the PDF** | Module D, Task 2, Task 4 |

**Golden rule: only edit your own files.** Then nobody waits for anybody and merging never conflicts.

---

## 1. Why you can work independently

The repo on `main` already has:

- All the reference code from the assignment, compiling and running.
- **Every new function already declared with its final name, inputs and return type.** Its body just throws `"TODO(Member X) ..."`.
- `main.cpp` already has a menu. Anything not finished yet prints an error instead of crashing.

So Member 3 can write `main.cpp` code that calls `edmondsKarp(...)` today, even though Member 2 hasn't written it yet. It will just print the TODO error until Member 2's branch is merged.

**Do not change a function's name, parameters or return struct.** Other people code against them. If you really need a change, tell the group first.

You may freely add **private helper functions** inside your own class / file.

---

## 2. One-time setup (everyone)

### 2.1 Get a C++17 compiler

You need **g++ 9 or newer**. Check with `g++ --version`.
⚠️ The old "MinGW.org" g++ 6.3 that many of us have is **too old** (no C++17).

Pick one:

- **Windows (recommended): MSYS2.** Install from https://www.msys2.org, open the *MSYS2 UCRT64* terminal, run
  `pacman -S mingw-w64-ucrt-x86_64-gcc make git`
- **Windows: WSL Ubuntu:** `sudo apt install g++ make git`
- **Mac:** `xcode-select --install` (gives clang, works fine)
- **Linux:** `sudo apt install g++ make`

### 2.2 Clone and switch to YOUR branch

```bash
git clone https://github.com/burntRoti/dsa-assignemtn-haha.git
cd dsa-assignemtn-haha
git checkout member1-shortest-paths     # or member2-network-flow / member3-dag-cli-bench
```

### 2.3 Check it builds

```bash
make          # builds ./graph_engine and ./unit_tests
make test     # should print 3x [PASS] and "All tests passed."
./graph_engine
```

No `make`? Use this directly:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/main.cpp -o graph_engine
g++ -std=c++17 -O2 -Wall -Wextra -Iinclude src/unit_tests.cpp -o unit_tests
```

---

## 3. Daily workflow

```bash
# work on your files...
make && make test               # must compile with ZERO warnings
git add <your files>
git commit -m "Implement A* search"
git push                         # pushes to your own branch
```

When your part is done: open a **Pull Request** on GitHub from your branch into `main`. Someone else glances at it, then merge.

---

## 4. Rules from the assignment (marks are lost for these)

1. **No `new` / `delete`.** Use `std::vector`, STL containers, `std::unique_ptr`.
2. **Zero warnings** with `-Wall -Wextra`. Use `static_cast<int>(v.size())` when comparing with `int`.
3. **No O(V²) brute force** where O((V+E) log V) or O(E log E) is expected.
4. **Randomness only via `std::mt19937` with a fixed seed** so results are reproducible.
5. Graphs go up to **V = 100,000, E = 2,000,000**. So:
   - **No recursion for DFS** (stack overflow). Use `std::stack`.
   - Use `long long` for anything like V*V or sums of capacities.

---

## 5. Member 1 — Graph + Shortest Paths + A* (Task 3)

**Files:** `include/Graph.hpp`, `include/ShortestPath.hpp`, `testModuleAB()` in `src/unit_tests.cpp`

### 5.1 `Graph.hpp` (Module A)

Already done: constructor, `addEdge`, `loadFromFile`, `generateRandom`, `bfsAndBipartiteCheck`, `getNumEdges`.

TODO:
- [ ] `isDense()` → `true` if `E > V*V/4`. Use `long long`.
- [ ] `toAdjacencyMatrix()` → `V x V` matrix of `double`. `INF` = no edge, `0` on the diagonal, keep the smallest weight on parallel edges.
- [ ] `isBipartite()` → run the BFS colouring from **every uncoloured vertex**, so disconnected graphs are handled.

### 5.2 `ShortestPath.hpp` (Module B)

Already done: `dijkstra` (reference), `bellmanFord` (reference), `PathResult::reconstructPath`.

TODO:
- [ ] In `dijkstra`: increment `res.statesPopped` on every `pq.pop()`.
- [ ] In `dijkstra`: if `target != -1`, `break` as soon as `target` is popped (not stale). Remove the `(void)target;` line.
- [ ] `reconstructPath`: return empty path if `target` is out of range.

### 5.3 Task 3 — A* vs Dijkstra (in `ShortestPath.hpp`)

- [ ] `generateGeometricGraph(V, E, directed, seed)`
  - `std::mt19937 rng(seed)`; give each vertex a random `Point{x, y}` in `[0, 1000]`.
  - For each of E edges: random `u != v`, weight = `euclid(u, v) * uniform(1.0, 1.5)`.
    (weight ≥ straight-line distance ⇒ heuristic is **admissible**, A* stays correct.)
  - Return `GeometricGraph{ graph, coords }`.
- [ ] `aStar(g, coords, source, target)`
  - Same as Dijkstra, but the priority queue key is `dist[u] + h(u)` where `h(u) = euclid(u, target)`.
  - Count pops in `statesPopped`. Stop when `target` is popped.
- [ ] `compareDijkstraVsAStar(gg, numQueries = 20, seed)`
  - 20 random `(s, t)` pairs. For each, time `dijkstra(g, s, t)` and `aStar(...)` with `std::chrono` in **microseconds**.
  - Fill one `QueryComparison` per query. Distances must match (check with `std::abs(a - b) < 1e-6`).

### 5.4 Tests (`testModuleAB()`)

Ideas are listed as comments in the function: BFS on a path, even/odd cycle bipartite, disconnected graph, Dijkstra on the 6-hub network (0 → 5 = **14.0**), Bellman-Ford with a negative cycle, A* distance == Dijkstra distance.

### 5.5 Report (your section)

Complexity of BFS O(V+E), Dijkstra O((V+E) log V), Bellman-Ford O(VE), A*. Table/graph of the 20 queries: average pops and µs, Dijkstra vs A*, and why A* pops fewer states.

---

## 6. Member 2 — Network Optimization + Max Flow (Task 1) + Dataset + Plots + Report

**Files:** `include/NetworkOpt.hpp`, `data/city_transit.txt`, `scripts/plot_benchmarks.py`, `README.md`, `testModuleC()` in `src/unit_tests.cpp`, `report/`

### 6.1 `NetworkOpt.hpp` (Module C)

Already done: `DisjointSetUnion` (path compression + union by rank), `computeKruskalMST`.

### 6.2 Task 1 — Edmonds-Karp (`edmondsKarp(g, source, sink)`)

- [ ] Build a residual graph **inside the function** (simplest: edge list + adjacency of edge indices; each edge stored with its reverse edge of capacity 0). Use `Edge::capacity`.
  Undirected graph? `addEdge` already put the edge in both lists, so just loop over every `u` and every neighbour — it works for both.
- [ ] Loop: BFS from source to find a shortest augmenting path, find the bottleneck, push flow, repeat until no path.
- [ ] After that: BFS once more from source on edges with remaining capacity > 0 → `sourceSide`.
- [ ] `minCutEdges` = every original edge `u → v` with `sourceSide[u] && !sourceSide[v]`.
- [ ] Throw `std::invalid_argument` if `source == sink`; validate vertices.
- Check: sum of capacities of `minCutEdges` == `maxFlow`.

### 6.3 Dataset `data/city_transit.txt`

Currently holds the 6-node demo network as a placeholder. Replace with a **50-node** weighted transit network, same format:

```
50 <E> 0
u v weight capacity
...
```

Make sure it is **connected** (e.g. a ring 0-1-2-…-49-0 plus ~100 random extra edges), weights 1–20, capacities 10–100. You can generate it with a short Python script with a fixed seed (keep the script in `scripts/`).

### 6.4 Plot script `scripts/plot_benchmarks.py`

- [ ] Read `data/benchmark_results.csv` (columns below) with `pandas` + `matplotlib`.
- [ ] One figure per algorithm: runtime vs V, separate line for `sparse` and `dense`, plus a dashed line for the theoretical Big-O curve scaled to match (e.g. `c * (V+E) * log V`).
- [ ] Save PNGs into `report/`.

The CSV (written by Member 3's benchmark runner) looks exactly like this — create a fake one by hand to build your script before the real one exists:

```
algorithm,V,E,density,time_ms
Dijkstra,1000,3000,sparse,0.41
Dijkstra,1000,20000,dense,1.92
Kruskal,1000,3000,sparse,0.33
```

Algorithm names: `BFS, Dijkstra, BellmanFord, Kruskal, EdmondsKarp, TopoSort, Kosaraju, AStar`.

### 6.5 Tests (`testModuleC()`)

Kruskal exact cost, disconnected → `isConnected == false`, directed → throws, Edmonds-Karp on the CLRS example (max flow **23**), unreachable sink → 0.

### 6.6 README + Report (you assemble it)

- Fill in names in the README contribution table (you are the only one editing `README.md`).
- Collect sections from Members 1 and 3 (Google Doc is easiest), add your Module C / Task 1 section, plots, and an architecture diagram (4 headers → main.cpp / unit_tests.cpp).
- Export as `report/GroupXX_Technical_Report.pdf`.

---

## 7. Member 3 — DAG + Kosaraju (Task 2) + CLI + Benchmarks (Task 4)

**Files:** `include/DagAnalytics.hpp`, `src/main.cpp`, `testModuleD()` in `src/unit_tests.cpp`

### 7.1 `DagAnalytics.hpp` (Module D)

Already done: `topologicalSort` (Kahn).

### 7.2 Task 2 — Kosaraju (`kosarajuSCC(g)`)

- [ ] Throw `std::logic_error` if the graph is not directed.
- [ ] Pass 1: **iterative** DFS on `g`, push each vertex to an `order` list when it finishes.
- [ ] Build the transposed graph locally (`std::vector<std::vector<int>>`).
- [ ] Pass 2: go through `order` in reverse, iterative DFS on the transpose; each DFS = one SCC → fill `componentId`, `componentSizes`.
- [ ] `numComponents`, `largestComponentSize`.
- [ ] `deadEndStations` = vertices with **no outgoing edges**.
- [ ] `trapStations` = vertices in an SCC that has **no edge leaving to another SCC** (a sink SCC). Only fill when `numComponents > 1`.

### 7.3 CLI menu (`src/main.cpp`)

The menu and `runReferenceDemo()` already work. Fill in the TODO functions — the comments in each say exactly what to print:
- [ ] `runModuleA_B()` — load file, BFS, bipartite, Dijkstra, Bellman-Ford, print a path.
- [ ] `runModuleC()` — Kruskal + `edmondsKarp` (ask for S and T).
- [ ] `runModuleD()` — topological sort + `kosarajuSCC`.
- [ ] `runAStarComparison()` — `generateGeometricGraph(10000, 50000, false)` → `compareDijkstraVsAStar(gg, 20)` → print table + averages.

Until the others merge, these will print `Error: TODO(Member X)...` — that's expected.

### 7.4 Task 4 — Benchmark runner (`runBenchmarks()`, also `./graph_engine --bench`)

- [ ] For `V` in `{1000, 5000, 10000, 50000, 100000}`, for `sparse (E = 3V)` and `dense (E = 20V)`:
  - Undirected graph via `Graph::generateRandom(V, E, false, 100.0, seed)` → time BFS, Dijkstra, BellmanFord, Kruskal, EdmondsKarp, AStar (use `generateGeometricGraph`).
  - Directed graph via `Graph::generateRandom(V, E, true, 100.0, seed)` → time TopoSort, Kosaraju.
- [ ] Time each call with `std::chrono::high_resolution_clock`, in **milliseconds**.
- [ ] Write `data/benchmark_results.csv` with header `algorithm,V,E,density,time_ms`. Use `E = g.getNumEdges()`.
- [ ] Slow algorithms (BellmanFord, EdmondsKarp) may take forever at 100k dense. Skip them above a limit (e.g. V > 10,000), print "skipped", and say so in the report.
- [ ] Commit the generated CSV once everything is merged (final step).

### 7.5 Tests (`testModuleD()`)

Topo order respects every edge, undirected throws, 3-cycle + lone vertex = 2 SCCs (largest 3), single vertex = 1 SCC, small trap example.

### 7.6 Report (your section)

Kahn O(V+E), Kosaraju O(V+E), SCC results on a sample, and Task 4 discussion: do measured curves follow the Big-O curves? (Member 2 makes the plots.)

---

## 8. Shared file: `src/unit_tests.cpp`

Everyone edits it, but **only inside your own function** (`testModuleAB` / `testModuleC` / `testModuleD`). They're separated by big banner comments, so Git merges them without conflicts. Don't touch `main()` or other people's functions.

---

## 9. Final integration (do together, after all 3 PRs are merged)

1. `git checkout main && git pull`
2. `make clean && make` → **zero warnings**
3. `make test` → all pass
4. `./graph_engine` → try every menu option
5. `make bench` → generates `data/benchmark_results.csv` (Member 3 commits it)
6. `python scripts/plot_benchmarks.py` → plots in `report/` (Member 2)
7. Member 2 finishes the PDF → `report/GroupXX_Technical_Report.pdf`
8. Zip as `GroupXX_GraphCapstone.zip` with this layout (delete `graph_engine`, `unit_tests`, `.exe` files first):

```
GroupXX_GraphCapstone/
├── Makefile
├── README.md
├── include/  Graph.hpp  ShortestPath.hpp  NetworkOpt.hpp  DagAnalytics.hpp
├── src/      main.cpp  unit_tests.cpp
├── data/     city_transit.txt  benchmark_results.csv
└── report/   GroupXX_Technical_Report.pdf
```

(`scripts/` and `guide.md` can be removed from the zip or left in — ask the instructor if unsure.)

---

## 10. Stuck?

- Function signature feels wrong → message the group before changing it.
- Something in another member's file is broken → tell them, don't fix it in your branch.
- Need another member's function to test yours → write a tiny fake version **in your test** or wait; don't edit their file.
