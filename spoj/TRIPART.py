import sys, math
from collections import deque
def norm(tri):
    tri = sorted(tri)
    c = tri[2]
    return (tri[0]/c, tri[1]/c)
def count_styles(a, b, c):
    start = norm((float(a), float(b), float(c)))
    seen = [start]
    dq = deque([start])
    eps = 1e-7
    while dq:
        s0, s1 = dq.popleft()
        # sides normalized: s0 <= s1 <= 1
        x, y, z = s0, s1, 1.0
        m = 0.5 * math.sqrt(max(0.0, 2*x*x + 2*y*y - z*z))
        for base in (x, y):
            nt = norm((base, z*0.5, m))
            found = False
            for t in seen:
                if abs(t[0]-nt[0]) < eps and abs(t[1]-nt[1]) < eps:
                    found = True; break
            if not found:
                seen.append(nt); dq.append(nt)
    return len(seen)
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    a = int(d[p]); b = int(d[p+1]); c = int(d[p+2]); p += 3
    out.append(str(count_styles(a, b, c)))
sys.stdout.write("\n".join(out) + "\n")
