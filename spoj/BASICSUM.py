import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
n = int(d[0]); Q = int(d[1]); p = 2
A = [int(x) for x in d[p:p+n]]; p += n
total = sum(A)
pref = [0]*(2*n+1)
for i in range(2*n):
    pref[i+1] = pref[i] + A[i % n]
out = []
for _ in range(Q):
    K = int(d[p]); B = int(d[p+1]); p += 2
    q, rem = divmod(K, n)
    s = (B-1) % n
    ans = q*total + (pref[s+rem] - pref[s])
    out.append(str(ans))
sys.stdout.write('\n'.join(out) + '\n')
