import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    n = int(d[p]); mod = int(d[p+1]); p += 2
    a = d[p:p+n]; p += n
    b = d[p:p+n]; p += n
    if mod == 1:
        out.append("0")
        continue
    s = 0
    for i in range(n):
        s = (s + pow(int(a[i]), int(b[i]), mod)) % mod
    out.append(str(s))
sys.stdout.write("\n".join(out) + "\n")
