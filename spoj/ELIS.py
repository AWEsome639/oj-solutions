import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0]); a = [int(x) for x in d[1:1+n]]
dp = [1]*n
for i in range(n):
    for j in range(i):
        if a[j] < a[i] and dp[j] + 1 > dp[i]:
            dp[i] = dp[j] + 1
print(max(dp) if n else 0)
