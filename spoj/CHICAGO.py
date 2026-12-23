import sys, heapq
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
p = 0; total = len(d); out = []
while p + 1 < total:
    n = int(d[p]); m = int(d[p+1]); p += 2
    if n == 0: break
    adj = [[] for _ in range(n+1)]
    for _ in range(m):
        a = int(d[p]); b = int(d[p+1]); pr = int(d[p+2]); p += 3
        pr = pr/100.0
        adj[a].append((b, pr)); adj[b].append((a, pr))
    dist = [0.0]*(n+1)
    dist[1] = 1.0
    used = [False]*(n+1)
    heap = [(-1.0, 1)]
    while heap:
        nd, u = heapq.heappop(heap)
        nd = -nd
        if used[u]: continue
        used[u] = True
        if u == n: break
        for v, pr in adj[u]:
            if not used[v]:
                cand = nd * pr
                if cand > dist[v]:
                    dist[v] = cand
                    heapq.heappush(heap, (-cand, v))
    out.append("%.6f percent" % (dist[n]*100.0))
sys.stdout.write("\n".join(out) + "\n")
