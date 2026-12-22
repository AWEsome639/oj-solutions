import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); qs = [int(x) for x in d[1:1+T]]
mx = max(qs) if qs else 0
MOD = 1000000007
M = mx // 2 + 1
# Catalan(m) = C(2m,m)/(m+1)
fact = [1] * (2*M + 2)
for i in range(1, 2*M + 2):
    fact[i] = fact[i-1] * i % MOD
invfact = [1] * (2*M + 2)
invfact[2*M+1] = pow(fact[2*M+1], MOD-2, MOD)
for i in range(2*M+1, 0, -1):
    invfact[i-1] = invfact[i] * i % MOD
cat = [0] * (M + 1)
for m in range(M + 1):
    c = fact[2*m] * invfact[m] % MOD * invfact[m] % MOD
    c = c * pow(m+1, MOD-2, MOD) % MOD
    cat[m] = c
out = []
for n in qs:
    if n % 2 == 1:
        out.append("0")
    else:
        out.append(str(cat[n//2]))
sys.stdout.write("\n".join(out) + "\n")
