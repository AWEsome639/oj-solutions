import sys
from collections import Counter
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    s = d[i]
    c = Counter(s)
    out.append(str(sum(v*v for v in c.values())))
sys.stdout.write("\n".join(out) + "\n")
