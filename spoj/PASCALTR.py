import sys
d = sys.stdin.read().split()
i = 0; out = []
while i < len(d):
    n = int(d[i]); i += 1
    if n == -1:
        break
    rows = d[i:i+n]; i += n
    a = [[int(ch) for ch in r] for r in rows]
    dp = [[0]*n for _ in range(n)]
    dp[0][0] = 1
    for r in range(n):
        for c in range(n):
            if r == 0 and c == 0:
                continue
            # accumulate from top/left predecessors? simpler: push from each cell
        # push style below
    dp = [[0]*n for _ in range(n)]
    dp[0][0] = 1
    for r in range(n):
        for c in range(n):
            v = dp[r][c]
            if v == 0:
                continue
            step = a[r][c]
            if step == 0:
                continue
            if r + step < n:
                dp[r+step][c] += v
            if c + step < n:
                dp[r][c+step] += v
    out.append(str(dp[n-1][n-1]))
sys.stdout.write("\n".join(out) + "\n")
