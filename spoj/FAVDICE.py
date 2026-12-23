import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    n = int(d[i])
    h = sum(1.0/k for k in range(1, n+1))
    out.append("%.2f" % (n * h))
sys.stdout.write("\n".join(out) + "\n")
