import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    n = int(d[p]); q = int(d[p+1]); p += 2
    pref = [0]*(n+1)
    mn = 10**18
    for i in range(1, n+1):
        v = int(d[p]); p += 1
        if v < mn: mn = v
        pref[i] = mn
    for _ in range(q):
        b = int(d[p]); p += 1
        out.append(str(pref[b]))
sys.stdout.write("\n".join(out) + "\n")
