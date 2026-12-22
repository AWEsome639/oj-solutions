import sys
MOD = 1000000007
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); qs = [int(x) for x in d[1:1+t]]
mx = max(qs) if qs else 0
fact = [1]*(mx+1)
for i in range(2, mx+1):
    fact[i] = fact[i-1]*i % MOD
out = [str(fact[n]) for n in qs]
sys.stdout.write("\n".join(out) + "\n")
