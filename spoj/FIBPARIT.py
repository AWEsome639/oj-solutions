import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    n = int(d[p]); k = int(d[p+1]); p += 2
    a, b = 0, 1 % k
    for ch in bin(n)[2:]:
        c = a * ((2*b - a) % k) % k
        d2 = (a*a + b*b) % k
        if ch == '0':
            a, b = c, d2
        else:
            a, b = d2, (c + d2) % k
    out.append(str(a % k))
sys.stdout.write("\n".join(out) + "\n")
