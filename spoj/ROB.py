import sys
def solve():
    d = sys.stdin.buffer.read().split()
    if not d:
        return
    t = int(d[0]); p = 1; out = []
    for _ in range(t):
        n = int(d[p]); k = int(d[p+1]); p += 2
        # max full rounds R: total = k^2*R(R-1)/2 + R*k(k+1)/2 <= n
        lo, hi = 0, 1
        while k*k*hi*(hi-1)//2 + hi*k*(k+1)//2 <= n:
            hi *= 2
        while lo < hi:
            mid = (lo + hi + 1) // 2
            tot = k*k*mid*(mid-1)//2 + mid*k*(k+1)//2
            if tot <= n:
                lo = mid
            else:
                hi = mid - 1
        R = lo
        tot = k*k*R*(R-1)//2 + R*k*(k+1)//2
        rem = n - tot
        base = (k*R*(R-1))//2
        res = [base + i*R for i in range(1, k+1)]
        nxt = R*k + 1
        for i in range(k):
            if rem <= 0:
                break
            take = nxt + i
            if take > rem:
                take = rem
            res[i] += take
            rem -= take
        out.append(" ".join(map(str, res)))
    sys.stdout.write("\n".join(out) + "\n")
solve()
