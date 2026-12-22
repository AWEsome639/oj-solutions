import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
n = int(d[0]); qs = [int(x) for x in d[1:1+n]]
if not qs: sys.exit()
mx = max(qs)
u = [1]
i2 = i3 = i5 = 0
while len(u) < mx:
    a = u[i2]*2; b = u[i3]*3; c = u[i5]*5
    nxt = a if a < b else b
    if c < nxt: nxt = c
    u.append(nxt)
    if nxt == a: i2 += 1
    if nxt == b: i3 += 1
    if nxt == c: i5 += 1
sys.stdout.write("\n".join(str(u[k-1]) for k in qs) + "\n")
