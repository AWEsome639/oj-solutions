import sys, math
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    a = int(d[p]); b = int(d[p+1]); x = int(d[p+2]); y = int(d[p+3]); p += 4
    if a < b: a, b = b, a
    if x < y: x, y = y, x
    ok = False
    if x <= a and y <= b:
        ok = True
    elif y > b:
        ok = False
    else:
        s = x*x + y*y
        lhs = (x*x - y*y) * math.sqrt(s - a*a) + 2.0*a*x*y
        ok = lhs <= b * s + 1e-9
    out.append("Escape is possible." if ok else "Box cannot be dropped.")
sys.stdout.write("\n".join(out) + "\n")
