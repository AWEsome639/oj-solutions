import sys
from math import gcd
out = []
for line in sys.stdin.read().splitlines():
    p = line.split()
    if len(p) < 3:
        continue
    a, b, c = map(int, p[:3])
    if a == 0 and b == 0 and c == 0:
        break
    g = gcd(abs(a), abs(b))
    out.append("YES" if c % g == 0 else "NO")
sys.stdout.write("\n".join(out) + "\n")
