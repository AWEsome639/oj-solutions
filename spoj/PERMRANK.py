import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
fact = [1]*21
for i in range(1, 21):
    fact[i] = fact[i-1]*i
for _ in range(T):
    N = int(d[p]); p += 1
    perm = [int(x) for x in d[p:p+N]]; p += N
    unused = list(range(1, N+1))
    rank = 1
    for i in range(N):
        v = perm[i]
        idx = unused.index(v)
        rank += idx * fact[N-1-i]
        unused.pop(idx)
    out.append(str(rank))
sys.stdout.write("\n".join(out) + "\n")
