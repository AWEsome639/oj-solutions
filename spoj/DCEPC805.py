import sys
MOD = 1000000007
P = 500000003
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); qs = [int(x) for x in d[1:1+T]]
mx = max(qs) if qs else 0
fact = [1]*(2*mx+2)
for i in range(1, 2*mx+2):
    fact[i] = fact[i-1]*i % P
invfact = [1]*(2*mx+2)
invfact[2*mx+1] = pow(fact[2*mx+1], P-2, P)
for i in range(2*mx+1, 0, -1):
    invfact[i-1] = invfact[i]*i % P
def odd_catalan(n):
    # Catalan(n) odd iff n = 2^k - 1
    x = n + 1
    return x & (x - 1) == 0
out = []
for n in qs:
    c = fact[2*n] * invfact[n] % P * invfact[n] % P
    c = c * pow(n+1, P-2, P) % P
    par = 1 if odd_catalan(n) else 0
    if c % 2 != par:
        c += P
    out.append(str(pow(n, c, MOD)))
sys.stdout.write("\n".join(out) + "\n")
