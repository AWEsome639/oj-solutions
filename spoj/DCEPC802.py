import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
D = int(d[0]); N = int(d[1]); p = 2
g = [0]*(N+1); s = [0]*(N+1); b = [0]*(N+1)
for _ in range(D):
    a = int(d[p]); m = d[p+1]; p += 2
    if m == b'G': g[a] += 1
    elif m == b'S': s[a] += 1
    else: b[a] += 1
rows = []
for i in range(1, N+1):
    tot = g[i]+s[i]+b[i]
    if tot > 0:
        rows.append((-g[i], -s[i], -b[i], i, g[i], s[i], b[i], tot))
rows.sort()
out = ["Country Gold Silver Bronze Total"]
for _, _, _, i, gg, ss, bb, tot in rows:
    out.append("%d %d %d %d %d" % (i, gg, ss, bb, tot))
sys.stdout.write("\n".join(out) + "\n")
