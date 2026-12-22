import sys
d = sys.stdin.buffer.read().split()
if len(d) < 4:
    sys.exit()
X = int(d[0]); Y = int(d[1]); B = int(d[2]); H = int(d[3])
p = 4; out = []
while p + 1 < len(d):
    x = int(d[p]); y = int(d[p+1]); p += 2
    if x == 0 and y == 0:
        break
    if X < x < X + B and Y < y < Y + H:
        out.append("INSIDE")
    else:
        out.append("OUTSIDE")
sys.stdout.write("\n".join(out) + "\n")
