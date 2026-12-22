import sys, math
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    n = int(d[i])
    out.append(str(math.comb(2*n, n) // (n+1) % 1000000007))
sys.stdout.write("\n".join(out) + "\n")
