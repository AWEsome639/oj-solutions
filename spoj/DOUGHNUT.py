import sys
d = sys.stdin.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    c = int(d[p]); k = int(d[p+1]); w = int(d[p+2]); p += 3
    out.append("yes" if c * w <= k else "no")
sys.stdout.write("\n".join(out) + "\n")
