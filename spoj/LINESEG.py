import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    x1 = int(d[p]); y1 = int(d[p+1]); x2 = int(d[p+2]); y2 = int(d[p+3]); p += 4
    x3 = int(d[p]); y3 = int(d[p+1]); x4 = int(d[p+2]); y4 = int(d[p+3]); p += 4
    deg1 = (x1 == x2 and y1 == y2)
    deg2 = (x3 == x4 and y3 == y4)
    def on_seg(px, py, ax, ay, bx, by):
        return min(ax, bx) <= px <= max(ax, bx) and min(ay, by) <= py <= max(ay, by)
    if deg1 and deg2:
        out.append("POINT" if (x1 == x3 and y1 == y3) else "NO")
    elif deg1:
        out.append("POINT" if on_seg(x1, y1, x3, y3, x4, y4) else "NO")
    elif deg2:
        out.append("POINT" if on_seg(x3, y3, x1, y1, x2, y2) else "NO")
    else:
        h1 = (y1 == y2); h2 = (y3 == y4)
        if h1 and h2:
            if y1 != y3:
                out.append("NO")
            else:
                l = max(min(x1, x2), min(x3, x4)); r = min(max(x1, x2), max(x3, x4))
                if l > r: out.append("NO")
                elif l == r: out.append("POINT")
                else: out.append("SEGMENT")
        elif (not h1) and (not h2):
            if x1 != x3:
                out.append("NO")
            else:
                l = max(min(y1, y2), min(y3, y4)); r = min(max(y1, y2), max(y3, y4))
                if l > r: out.append("NO")
                elif l == r: out.append("POINT")
                else: out.append("SEGMENT")
        else:
            if h1:
                hy = y1; hxl = min(x1, x2); hxr = max(x1, x2)
                vx = x3; vyl = min(y3, y4); vyr = max(y3, y4)
            else:
                hy = y3; hxl = min(x3, x4); hxr = max(x3, x4)
                vx = x1; vyl = min(y1, y2); vyr = max(y1, y2)
            if hxl <= vx <= hxr and vyl <= hy <= vyr:
                out.append("POINT")
            else:
                out.append("NO")
sys.stdout.write("\n".join(out) + "\n")
