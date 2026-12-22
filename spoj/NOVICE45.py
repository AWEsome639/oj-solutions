import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; qs = []
maxN = 0
for i in range(T):
    N = int(d[p]); K = int(d[p+1]); p += 2
    qs.append((K, N, i))
    if N > maxN: maxN = N
MOD = 1000000007
dp = [0]*(maxN+1)
dp[0] = 1
curK = 0
ans = [0]*T
for K, N, idx in sorted(qs):
    while curK < K:
        curK += 1
        for s in range(curK, maxN+1):
            dp[s] = (dp[s] + dp[s-curK]) % MOD
    ans[idx] = dp[N]
sys.stdout.write("\n".join(map(str, ans)) + "\n")
