import sys, math
d = sys.stdin.buffer.read().split()
if len(d) < 3:
    sys.exit()
x = float(d[0]); y = float(d[1]); r = float(d[2])
ay = abs(y)
if ay >= r:
    ang = math.pi/2
else:
    ang = math.atan2(ay, math.sqrt(max(0.0, r*r - ay*ay)))
area = 0.5 * r * r * ang
print("%.3f" % area)
