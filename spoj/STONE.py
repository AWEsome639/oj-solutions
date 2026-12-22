import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    n = int(d[p]); p += 1
    pts = []
    for i in range(n):
        x = float(d[p]); y = float(d[p+1]); p += 2
        pts.append((x, y))
    area2 = 0.0; cx = 0.0; cy = 0.0
    for i in range(n):
        x0, y0 = pts[i]; x1, y1 = pts[(i+1) % n]
        cross = x0*y1 - x1*y0
        area2 += cross
        cx += (x0 + x1) * cross
        cy += (y0 + y1) * cross
    if abs(area2) < 1e-12:
        # degenerate fallback average
        cx = sum(x for x,y in pts)/n; cy = sum(y for x,y in pts)/n
    else:
        cx /= (3.0 * area2)
        cy /= (3.0 * area2)
    out.append("%.2f %.2f" % (cx + 0.0, cy + 0.0))
sys.stdout.write("\n".join(out) + "\n")
