import sys, math
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    c1 = int(d[p]); c2 = int(d[p+1]); C = int(d[p+2]); p += 3
    out.append("YES" if C % math.gcd(c1, c2) == 0 else "NO")
sys.stdout.write("\n".join(out) + "\n")
