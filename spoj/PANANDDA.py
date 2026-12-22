import sys
s = sys.stdin.readline().strip()
N = len(s)
INF = 10**18
dp = [INF] * (N + 1)
dp[0] = 0
for i in range(N):
    if dp[i] >= INF:
        continue
    for tok, cost in (("PAN", 3), ("DA", 2)):
        j = i
        for c in tok:
            if j < N and s[j] == c:
                j += 1
        if j > i and dp[j] > dp[i] + cost:
            dp[j] = dp[i] + cost
print(dp[N] - N)
