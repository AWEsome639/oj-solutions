import sys, math
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    A = int(d[p]); B = int(d[p+1]); p += 2
    s = A*A + B*B
    C = math.isqrt(s)
    if C*C == s:
        out.append("YES %d" % C)
    else:
        out.append("NO")
sys.stdout.write("\n".join(out) + "\n")
