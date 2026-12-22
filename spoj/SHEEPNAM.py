import sys
d = sys.stdin.buffer.read().split()
if len(d) < 3: sys.exit()
n = int(d[0]); X = int(d[1]); Y = int(d[2])
adj = [[] for _ in range(n+1)]
p = 3
for _ in range(n-1):
    a = int(d[p]); b = int(d[p+1]); w = int(d[p+2]); p += 3
    adj[a].append((b, w)); adj[b].append((a, w))
if X == Y:
    print(0); sys.exit()
dist = [-1]*(n+1)
dist[X] = 0
stack = [X]
while stack:
    u = stack.pop()
    if u == Y: break
    du = dist[u]
    for v, w in adj[u]:
        if dist[v] == -1:
            dist[v] = du + w
            stack.append(v)
print(dist[Y])
