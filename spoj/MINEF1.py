import sys
MOD = 1000000007
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
N = int(d[0]); grid = [d[1+i].decode() for i in range(N)]
dp = [0]*(N+1)
dp[1] = 1
for i in range(N):
    row = grid[i]
    for j in range(N):
        if row[j] == '#':
            dp[j+1] = 0
        else:
            dp[j+1] = (dp[j+1] + dp[j]) % MOD
print(dp[N] % MOD)
