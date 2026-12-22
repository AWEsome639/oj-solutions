import sys
d = sys.stdin.buffer.read().split()
if len(d) < 2:
    sys.exit()
A = d[0].decode(); B = d[1].decode()
n = len(A); m = len(B)
dp = [[0]*(m+1) for _ in range(n+1)]
for i in range(n):
    for j in range(m):
        if A[i] == B[j]:
            dp[i+1][j+1] = dp[i][j] + 1
        else:
            dp[i+1][j+1] = max(dp[i][j+1], dp[i+1][j])
print(dp[n][m])
