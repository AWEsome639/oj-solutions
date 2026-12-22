import sys, math
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for case in range(1, T+1):
    N = int(d[p]); M = int(d[p+1]); p += 2
    faces = [int(x) for x in d[p:p+M]]; p += M
    mx = max(faces) if faces else 0
    A = N - mx
    B = N
    g = math.gcd(A, B)
    out.append("Case #%d: %d/%d" % (case, A//g, B//g))
sys.stdout.write("\n".join(out) + "\n")
