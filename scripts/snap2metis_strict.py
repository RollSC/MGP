#!/usr/bin/env python3
import sys, argparse, collections
ap = argparse.ArgumentParser()
ap.add_argument("edge_txt")
ap.add_argument("out_metis")
args = ap.parse_args()
idmap = {}; next_id = 1
edges = set()
with open(args.edge_txt, "r", encoding="utf-8", errors="ignore") as f:
    for line in f:
        if not line or line[0] == '#': continue
        p = line.split()
        if len(p) < 2: continue
        a,b = p[0], p[1]
        if a == b: continue
        if a not in idmap: idmap[a] = next_id; next_id += 1
        if b not in idmap: idmap[b] = next_id; next_id += 1
        u,v = idmap[a], idmap[b]
        if u == v: continue
        if u > v: u,v = v,u
        edges.add((u,v))
n = len(idmap)
adj = [set() for _ in range(n+1)]
for u,v in edges:
    adj[u].add(v); adj[v].add(u)
m = len(edges)
with open(args.out_metis, "w") as out:
    out.write(f"{n} {m}\n")
    for u in range(1, n+1):
        out.write((" ".join(str(v) for v in sorted(adj[u]))) + "\n")
