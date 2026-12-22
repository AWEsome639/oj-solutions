import sys
d = sys.stdin.read().split()
if not d:
    sys.exit()
T = int(d[0]); idx = 1; out = []
for k in range(1, T+1):
    m = int(d[idx]); w = d[idx+1]; idx += 2
    out.append("%d %s" % (k, w[:m-1] + w[m:]))
sys.stdout.write("\n".join(out) + "\n")
