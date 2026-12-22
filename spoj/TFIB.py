import sys
from bisect import bisect_left, bisect_right
d = sys.stdin.read().split()
pairs = []; i = 0
while i + 1 < len(d):
    a = int(d[i]); b = int(d[i+1]); i += 2
    if a == 0 and b == 0:
        break
    pairs.append((a, b))
fibs = [1, 2]
mx = max((b for a, b in pairs), default=2)
while True:
    nxt = fibs[-1] + fibs[-2]
    if nxt > mx:
        break
    fibs.append(nxt)
out = []
for a, b in pairs:
    out.append(str(bisect_right(fibs, b) - bisect_left(fibs, a)))
sys.stdout.write('\n'.join(out) + ('\n' if out else ''))
