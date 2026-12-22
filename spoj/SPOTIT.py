import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    N = int(d[p]); L = int(d[p+1]); s = d[p+2].decode(); p += 3
    best = 0
    for i in range(N - L + 1):
        v = int(s[i:i+L], 2)
        if v > best: best = v
    out.append(str(best))
sys.stdout.write("\n".join(out) + "\n")
