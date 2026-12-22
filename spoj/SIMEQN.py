import sys
from math import comb
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
def g(m):
    if m < 0:
        return 0
    return (m + 1) * (m + 2) * (m + 3) // 6
for _ in range(T):
    N = int(d[p]); A = int(d[p+1]); B = int(d[p+2]); C = int(d[p+3]); p += 4
    sh = [A+1, B+1, C+1]
    ans = 0
    for mask in range(8):
        s = 0; bits = 0
        for i in range(3):
            if mask >> i & 1:
                s += sh[i]; bits += 1
        v = g(N - s)
        ans += -v if bits & 1 else v
    out.append(str(ans))
sys.stdout.write("\n".join(out) + "\n")
