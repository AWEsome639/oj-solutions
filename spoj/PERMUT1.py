import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
MAXK = 100
for _ in range(t):
    n = int(d[p]); k = int(d[p+1]); p += 2
    dp = [0]*(k+1)
    dp[0] = 1
    for i in range(2, n+1):
        ndp = [0]*(k+1)
        run = 0
        for j in range(k+1):
            run += dp[j]
            if j >= i: run -= dp[j-i]
            ndp[j] = run
        dp = ndp
    out.append(str(dp[k]))
sys.stdout.write("\n".join(out) + "\n")
