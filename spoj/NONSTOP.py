import sys
from fractions import Fraction
d = sys.stdin.buffer.read().split()
if len(d) < 12:
    sys.exit()
G = [0]*4; Y = [0]*4; R = [0]*4
for i in range(4):
    G[i] = int(d[3*i]); Y[i] = int(d[3*i+1]); R[i] = int(d[3*i+2])
dist = [50, 20, 40, 12, 10]
P = [G[i]+Y[i]+R[i] for i in range(4)]
lim = [G[i]+Y[i] for i in range(4)]
def passes(i, t):
    return (t % P[i]) < lim[i]
from functools import lru_cache
SPEEDS = [55,56,57,58,59,60]
def feasible(i, t):
    # can complete segments i..4 starting at time t
    if i == 5:
        return True
    for v in SPEEDS:
        nt = t + Fraction(dist[i]*3600, v)
        if i < 4 and not passes(i, nt):
            continue
        if feasible(i+1, nt):
            return True
    return False
cur = Fraction(0)
res = []
ok = True
for i in range(5):
    chosen = None
    for v in range(60, 54, -1):
        nt = cur + Fraction(dist[i]*3600, v)
        if i < 4 and not passes(i, nt):
            continue
        if feasible(i+1, nt):
            chosen = (v, nt)
            break
    if chosen is None:
        ok = False
        break
    res.append(chosen[0]); cur = chosen[1]
if ok:
    sys.stdout.write("\n".join(map(str, res)) + "\n")
else:
    print("not possible")
