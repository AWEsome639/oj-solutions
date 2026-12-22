import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for idx in range(1, T+1):
    n = int(d[idx])
    res = 0; p = 5
    while n > 0:
        if n & 1:
            res += p
        p *= 5
        n >>= 1
    out.append(str(res))
sys.stdout.write("\n".join(out) + "\n")
