import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    m = int(d[p]); n = int(d[p+1]); p += 2
    if m > n:
        m, n = n, m
    if m == 1:
        ans = 0
    elif m % 2 == 0:
        ans = m * (n // 2)
    else:
        ans = ((m - 1) // 2) * n
    out.append(str(ans))
sys.stdout.write("\n".join(out) + "\n")
