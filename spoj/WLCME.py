import sys
P = b"welcome to code"
lines = sys.stdin.buffer.read().splitlines()
if not lines:
    sys.exit()
t = int(lines[0].strip())
out = []
for i in range(1, t+1):
    s = lines[i] if i < len(lines) else b''
    dp = [0]*(len(P)+1)
    dp[0] = 1
    for c in s:
        for k in range(len(P), 0, -1):
            if P[k-1] == c:
                dp[k] += dp[k-1]
    out.append(str(dp[len(P)]))
sys.stdout.write("\n".join(out) + "\n")
