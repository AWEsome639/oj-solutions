import sys, math
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    a = float(d[p]); da = float(d[p+1]); db = float(d[p+2]); dc = float(d[p+3]); p += 4
    K = 1.5 * a * da
    b = a * da / db
    c = a * da / dc
    R = a * b * c / (4.0 * K)
    val = 9.0 * R * R - (a*a + b*b + c*c)
    if val < 0.0: val = 0.0
    GH = (2.0 / 3.0) * math.sqrt(val)
    out.append("%.3f %.3f" % (K + 0.0, GH + 0.0))
sys.stdout.write("\n".join(out) + "\n")
