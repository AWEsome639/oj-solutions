import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    N = int(d[p]); M = int(d[p+1]); p += 2
    if N % M == 0:
        out.append("1")
        continue
    k = len(str(N))
    pw = pow(10, k, M)
    rem = N % M
    seen = bytearray(M)
    seen[rem] = 1
    x = 1
    ans = -1
    while True:
        rem = (rem * pw + N) % M
        x += 1
        if rem == 0:
            ans = x
            break
        if seen[rem]:
            ans = -1
            break
        seen[rem] = 1
    out.append(str(ans))
sys.stdout.write("\n".join(out) + "\n")
