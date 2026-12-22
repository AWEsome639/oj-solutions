import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    n = int(d[i])
    p, q = 1, 1
    for _ in range(n):
        p, q = p + 2*q, p + q
    out.append("%d/%d" % (p, q))
sys.stdout.write("\n".join(out) + "\n")
