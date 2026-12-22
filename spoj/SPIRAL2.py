import sys, math
dirs = ["North", "East", "South", "West"]
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    n = int(d[i]); m = n + 1
    k = (math.isqrt(1 + 4*m) - 1) // 2
    while k*(k+1) < m:
        k += 1
    while k > 0 and (k-1)*k >= m:
        k -= 1
    if m <= k*k:
        r = 2*k - 1
    else:
        r = 2*k
    out.append(dirs[(r-1) % 4])
sys.stdout.write("\n".join(out) + "\n")
