import math
import os
import pandas as pd
import matplotlib.pyplot as plt

csv_path = "data/benchmark_results.csv"
out_dir = "report"
os.makedirs(out_dir, exist_ok=True)

df = pd.read_csv(csv_path)

# theoretical cost functions used for the dashed reference curve
def big_o(algo, V, E):
    if algo in ("BFS", "TopoSort", "Kosaraju"):
        return V + E
    if algo in ("Dijkstra", "AStar"):
        return (V + E) * math.log2(max(V, 2))
    if algo == "Kruskal":
        return E * math.log2(max(E, 2))
    if algo == "BellmanFord":
        return V * E
    if algo == "EdmondsKarp":
        return V * E * E
    return V + E

labels = {
    "BFS": "O(V + E)",
    "TopoSort": "O(V + E)",
    "Kosaraju": "O(V + E)",
    "Dijkstra": "O((V + E) log V)",
    "AStar": "O((V + E) log V)",
    "Kruskal": "O(E log E)",
    "BellmanFord": "O(V * E)",
    "EdmondsKarp": "O(V * E^2)",
}

algos = ["BFS", "Dijkstra", "BellmanFord", "Kruskal", "EdmondsKarp", "TopoSort", "Kosaraju", "AStar"]

for algo in algos:
    sub = df[df["algorithm"] == algo]
    if sub.empty:
        continue

    plt.figure(figsize=(8, 5))
    for density in ("sparse", "dense"):
        part = sub[sub["density"] == density].sort_values("V")
        if part.empty:
            continue
        plt.plot(part["V"], part["time_ms"], marker="o", label=f"{density} (measured)")

        # scale theoretical curve to match the last measured point
        theo = [big_o(algo, v, e) for v, e in zip(part["V"], part["E"])]
        if theo[-1] > 0:
            scale = part["time_ms"].iloc[-1] / theo[-1]
            scaled = [t * scale for t in theo]
            plt.plot(part["V"], scaled, linestyle="--", alpha=0.7,
                     label=f"{density} {labels.get(algo, 'Big-O')}")

    plt.title(f"{algo} Runtime vs V")
    plt.xlabel("Vertices (V)")
    plt.ylabel("Time (ms)")
    plt.legend()
    plt.grid(True, alpha=0.3)
    plt.tight_layout()
    plt.savefig(os.path.join(out_dir, f"bench_{algo}.png"), dpi=150)
    plt.close()

print(f"saved plots to {out_dir}/")
