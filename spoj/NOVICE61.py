import sys, math
from collections import Counter
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    s = d[i].decode()
    cnt = Counter(s)
    res = math.factorial(len(s))
    for v in cnt.values():
        res //= math.factorial(v)
    out.append("Case %d: %d" % (i, res))
sys.stdout.write("\n".join(out) + "\n")
