import sys
from collections import deque
d = sys.stdin.buffer.read().split()
if len(d) < 3: sys.exit()
n = int(d[0]); m = int(d[1])
a = [0] + [int(x) for x in d[2:2+n]]
s = int(d[2+n])
def nbrs(u):
    res = []
    v = u + a[u]
    if v <= n: res.append(v)
    v = u + a[u] + 1
    if v <= n: res.append(v)
    if u == s:
        v = u - a[u]
        if v >= 1: res.append(v)
    return res
reach = [False]*(n+1)
reach[1] = True
dq = deque([1])
cnt = 1
while dq:
    u = dq.popleft()
    for v in nbrs(u):
        if not reach[v]:
            reach[v] = True; cnt += 1; dq.append(v)
indeg = [0]*(n+1)
for u in range(1, n+1):
    if reach[u]:
        for v in nbrs(u):
            indeg[v] += 1
q = deque([u for u in range(1, n+1) if reach[u] and indeg[u] == 0])
dist = [-10**18]*(n+1)
dist[1] = 0
order = []
while q:
    u = q.popleft()
    order.append(u)
    du = dist[u]
    for v in nbrs(u):
        if du + 1 > dist[v]: dist[v] = du + 1
        indeg[v] -= 1
        if indeg[v] == 0: q.append(v)
if len(order) < cnt:
    print("WINNER")
else:
    mx = max(dist[u] for u in range(1, n+1) if reach[u])
    print("WINNER" if mx >= m else "LOSER")
