import sys
d = sys.stdin.buffer.read().split()
p = 0; out = []
while p + 1 < len(d):
    n = int(d[p]); k = int(d[p+1]); p += 2
    if n == 0 and k == 0:
        break
    a = [int(x) for x in d[p:p+n]]; p += n
    # dp[l][i]: number of increasing subsequences of length l ending at i
    dp = [[0]*n for _ in range(k+1)]
    for i in range(n):
        dp[1][i] = 1
    for l in range(2, k+1):
        for i in range(n):
            s = 0
            ai = a[i]
            for j in range(i):
                if a[j] < ai:
                    s += dp[l-1][j]
            dp[l][i] = s
    out.append(str(sum(dp[k])))
sys.stdout.write("\n".join(out) + "\n")
