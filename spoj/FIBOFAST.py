import sys
MOD = 1000000007
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    n = int(d[i])
    a, b = 0, 1 % MOD
    for ch in bin(n)[2:]:
        c = a * ((2*b - a) % MOD) % MOD
        d2 = (a*a + b*b) % MOD
        if ch == '0':
            a, b = c, d2
        else:
            a, b = d2, (c + d2) % MOD
    out.append(str(a % MOD))
sys.stdout.write("\n".join(out) + "\n")
