import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
k = int(d[0]); p = 1; out = []
for _ in range(k):
    N = int(d[p]); E = int(d[p+1]); T = int(d[p+2]); p += 3
    ts = [int(x) for x in d[p:p+N]]; p += N
    mx = max(ts)
    def ok(W):
        ps = []
        for t in ts:
            rem = W - T - t
            if rem < 0:
                return False
            ps.append(rem // T)
        ps.sort()
        for idx in range(N):
            if idx // E > ps[idx]:
                return False
        return True
    lo = mx + T - 1
    hi = mx + ((N + E - 1) // E) * T
    while lo + 1 < hi:
        mid = (lo + hi) // 2
        if ok(mid):
            hi = mid
        else:
            lo = mid
    out.append(str(hi))
sys.stdout.write("\n".join(out) + "\n")
