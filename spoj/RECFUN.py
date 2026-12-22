import sys, math
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    k = int(d[p]); n = int(d[p+1]); p += 2
    out.append(str(math.comb(n + k, k + 1)))
sys.stdout.write("\n".join(out) + "\n")
