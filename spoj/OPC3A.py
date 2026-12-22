import sys
MOD = 1000000007
PHI = MOD - 1
def fib(n):
    if n == 0:
        return (0, 1 % PHI)
    a, b = fib(n >> 1)
    c = a * ((2*b - a) % PHI) % PHI
    d = (a*a + b*b) % PHI
    if n & 1:
        return (d, (c + d) % PHI)
    return (c, d)
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    n = int(d[i])
    if n == 0:
        out.append("1")
    else:
        fi = fib(n)[0]
        out.append(str(pow(2, fi, MOD)))
sys.stdout.write("\n".join(out) + "\n")
