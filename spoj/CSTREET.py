import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    price = int(d[p]); n = int(d[p+1]); m = int(d[p+2]); p += 3
    edges = []
    for _ in range(m):
        a = int(d[p]); b = int(d[p+1]); c = int(d[p+2]); p += 3
        edges.append((c, a, b))
    edges.sort()
    parent = list(range(n+1))
    def find(x):
        while parent[x] != x:
            parent[x] = parent[parent[x]]
            x = parent[x]
        return x
    total = 0
    for c, a, b in edges:
        ra = find(a); rb = find(b)
        if ra != rb:
            parent[ra] = rb
            total += c
    out.append(str(total * price))
sys.stdout.write("\n".join(out) + "\n")
