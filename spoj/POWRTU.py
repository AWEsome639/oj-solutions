import sys, math
MOD = 1000000007
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    a = int(d[p]); b = int(d[p+1]); n = int(d[p+2]); p += 3
    exp = math.comb(2*n, n)
    if a == 0:
        ans = 1 if b == 0 else 0
    else:
        E = pow(b, exp, MOD-1)
        ans = pow(a, E, MOD)
    out.append(str(ans))
sys.stdout.write("\n".join(out) + "\n")
