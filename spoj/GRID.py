import sys, math
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    m = int(d[p]); n = int(d[p+1]); K = int(d[p+2]); p += 3
    out.append(str(math.comb(m + n, m) % K))
sys.stdout.write("\n".join(out) + "\n")
