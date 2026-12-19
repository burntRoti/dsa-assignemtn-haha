import random

V = 50
extra_edges = 100
seed = 42

rng = random.Random(seed)
edges = []
seen = set()

# ring so the graph is always connected
for i in range(V):
    u = i
    v = (i + 1) % V
    w = rng.randint(1, 20)
    cap = rng.randint(10, 100)
    edges.append((u, v, w, cap))
    seen.add((min(u, v), max(u, v)))

# add random extra edges without duplicates or self loops
while len(edges) < V + extra_edges:
    u = rng.randint(0, V - 1)
    v = rng.randint(0, V - 1)
    if u == v:
        continue
    key = (min(u, v), max(u, v))
    if key in seen:
        continue
    seen.add(key)
    w = rng.randint(1, 20)
    cap = rng.randint(10, 100)
    edges.append((u, v, w, cap))

out = open("data/city_transit.txt", "w")
out.write(f"{V} {len(edges)} 0\n")
for u, v, w, cap in edges:
    out.write(f"{u} {v} {w} {cap}\n")
out.close()

print(f"wrote {len(edges)} edges to data/city_transit.txt")
