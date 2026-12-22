import sys
from bisect import bisect_right
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
tails = []
for tok in d:
    x = int(tok)
    p = bisect_right(tails, x)
    if p == len(tails):
        tails.append(x)
    else:
        tails[p] = x
print(len(d) - len(tails))
