# Python program for MST of college campus graph using Kruskal & Prim 
# Nodes represent departments (0: CSE, 1: IT, 2: E&TC, 3: MECH, 4: CIVIL) 
# ---------------------- Kruskal's Algorithm ---------------------- 
class DisjointSet: 
def __init__(self, n): 
self.parent = list(range(n)) 
def find(self, u): 
if self.parent[u] != u: 
self.parent[u] = self.find(self.parent[u]) 
return self.parent[u] 
def union(self, u, v): 
pu, pv = self.find(u), self.find(v) 
if pu != pv: 
self.parent[pu] = pv 
def kruskal(n, edges): 
edges.sort(key=lambda x: x[2])  # sort by weight 
ds = DisjointSet(n) 
mst = [] 
total_weight = 0 
for u, v, w in edges: 
if ds.find(u) != ds.find(v): 
ds.union(u, v) 
mst.append((u, v, w)) 
total_weight += w 
return mst, total_weight 
# ---------------------- Prim's Algorithm ---------------------- 
import heapq 
def prim(n, adj): 
visited = [False] * n 
min_heap = [(0, 0, -1)]  # (weight, node, parent) 
mst = [] 
total_weight = 0 
while min_heap: 
w, u, parent = heapq.heappop(min_heap) 
if visited[u]:  
continue
visited[u] = True 
if parent != -1: 
mst.append((parent, u, w)) 
total_weight += w 
for v, weight in adj[u]: 
if not visited[v]: 
heapq.heappush(min_heap, (weight, v, u)) 
return mst, total_weight 
# ---------------------- Main Code ---------------------- 
departments = ["CSE", "IT", "E&TC", "MECH", "CIVIL"] 
n = len(departments) 
# Edges (u, v, weight) - distances between departments 
edges = [ 
(0, 1, 2), (0, 2, 3), (1, 2, 1), 
(1, 3, 4), (2, 3, 5), (3, 4, 7), (2, 4, 6) 
] 
# Adjacency list for Prim's 
adj = [[] for _ in range(n)] 
for u, v, w in edges: 
adj[u].append((v, w)) 
adj[v].append((u, w)) 
# Kruskal's MST 
mst_kruskal, total_kruskal = kruskal(n, edges) 
print("Kruskal's MST:") 
for u, v, w in mst_kruskal: 
print(f"{departments[u]} - {departments[v]} : {w}") 
print("Total weight:", total_kruskal) 
# Prim's MST 
mst_prim, total_prim = prim(n, adj) 
print("\nPrim's MST:") 
for u, v, w in mst_prim: 
print(f"{departments[u]} - {departments[v]} : {w}") 
print("Total weight:", total_prim)
    