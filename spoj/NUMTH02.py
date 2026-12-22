import sys
d = sys.stdin.buffer.read().split()
if len(d) < 4:
    sys.exit()
b = int(d[0]); n = int(d[1]); r = int(d[2]); p = int(d[3])
xs = [int(x) for x in d[4:4+p]]
eb = pow(b, n, r)
s = sum(xs)
ans2 = s % eb if eb > 0 else 0
print(eb, ans2)
