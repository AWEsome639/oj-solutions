import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    N = int(d[p]); M = int(d[p+1]); p += 2
    rows = [d[p+i].decode() for i in range(N)]; p += N
    res = []
    for c in range(M):
        for r in range(N):
            res.append(rows[r][c])
    out.append("".join(res))
sys.stdout.write("\n".join(out) + "\n")
