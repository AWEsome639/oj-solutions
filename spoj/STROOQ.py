import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
res = [192, 448, 592, 808]  # placeholder replaced below if needed
res = [r for r in range(1000) if pow(r,3,1000)==888]
t = int(d[0]); p = 1; out = []
for _ in range(t):
    if p >= len(d): break
    k = int(d[p]); p += 1
    q, idx = divmod(k-1, len(res))
    out.append(str(1000*q + res[idx]))
sys.stdout.write("\n".join(out) + "\n")
