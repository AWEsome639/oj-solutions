import sys
from decimal import Decimal, getcontext
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1
getcontext().prec = 30000
out = []
for _ in range(t):
    a = Decimal(d[p].decode()); b = Decimal(d[p+1].decode()); p += 2
    out.append(format(a*b, 'f'))
sys.stdout.write("\n".join(out) + "\n")
