# Smart City Graph Analytics Engine (C++17)

CS 250 Assignment 3 — Graph Analytics & Network Optimization Engine.

> Team: read [guide.md](guide.md) first. It says who does what.

## Build

Requires g++ 9 or newer (C++17) and `make`.

```bash
make            # builds graph_engine and unit_tests
make test       # runs unit tests
make bench      # writes data/benchmark_results.csv
make clean
```

On Windows use `mingw32-make` instead of `make` (from Git Bash or MSYS2).

## CLI usage

```bash
./graph_engine           # interactive menu
./graph_engine --bench   # run Task 4 benchmarks only
```

Graph file format (`data/*.txt`):

```
<V> <E> <isDirected 0/1>
<u> <v> <weight> <capacity>     # E lines, 0-indexed vertices
```

## Team member contributions

| Member | Name / Qalam ID | Contribution |
|---|---|---|
| Member 1 | Muhammad Ayaan - 553280 | Module A (Graph), Module B (Dijkstra, Bellman-Ford, A*), Task 3 |
| Member 2 | Mustafa - 540288 | Module C (DSU, Kruskal, Edmonds-Karp + min cut), Task 1, dataset, plots, report |
| Member 3 | Zaynab Naqqi Raja - 543789 | Module D (Kahn, Kosaraju), Task 2, CLI menu, benchmark runner (Task 4) |
