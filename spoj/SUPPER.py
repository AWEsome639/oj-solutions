import sys
from bisect import bisect_left
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
p = 0; out = []; total = len(d)
for _ in range(10):
    if p >= total: break
    n = int(d[p]); p += 1
    a = [int(x) for x in d[p:p+n]]; p += n
    f = [0]*n
    tails = []
    for i in range(n):
        v = a[i]
        pos = bisect_left(tails, v)
        if pos == len(tails): tails.append(v)
        else: tails[pos] = v
        f[i] = pos + 1
    L = len(tails)
    g = [0]*n
    tails = []
    for i in range(n-1, -1, -1):
        v = -a[i]
        pos = bisect_left(tails, v)
        if pos == len(tails): tails.append(v)
        else: tails[pos] = v
        g[i] = pos + 1
    sup = sorted(a[i] for i in range(n) if f[i] + g[i] - 1 == L)
    out.append(str(len(sup)))
    out.append(' '.join(str(x) for x in sup))
sys.stdout.write("\n".join(out) + "\n")
