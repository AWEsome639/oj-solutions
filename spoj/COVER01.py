import sys
MOD = 100000007
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); qs = [int(x) for x in d[1:1+T]]
mx = max(qs) if qs else 0
f = [0]*(mx+2)
f[0] = 1
f[1] = 1 % MOD
for i in range(2, mx+1):
    f[i] = (f[i-1] + f[i-2]) % MOD
out = [str(f[n]) for n in qs]
sys.stdout.write("\n".join(out) + "\n")
