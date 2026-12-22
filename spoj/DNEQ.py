import sys
from decimal import Decimal
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    N = int(d[p]); A = Decimal(d[p+1].decode()); B = Decimal(d[p+2].decode()); p += 3
    v = Decimal(N) * A + B
    s = format(v, 'f')
    if '.' in s:
        s = s.rstrip('0').rstrip('.')
    out.append(s)
sys.stdout.write("\n".join(out) + "\n")
