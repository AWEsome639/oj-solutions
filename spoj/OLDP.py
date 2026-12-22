import sys, math
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    S = float(d[p]); L = float(d[p+1]); R = float(d[p+2]); p += 3
    V = 2*S*R + math.pi/2*L*R*R + 4.0/3.0*math.pi*R*R*R
    out.append("%.3f" % V)
sys.stdout.write("\n".join(out) + "\n")
