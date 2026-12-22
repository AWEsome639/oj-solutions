import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    m = int(d[p]); n = int(d[p+1]); p += 2
    if m == 0:
        out.append("0"); continue
    if n == 1:
        out.append(str(m)); continue
    total = 0; nodes = 1; h = 0
    while total < m:
        total += nodes
        h += 1
        nodes *= n
    out.append(str(h))
sys.stdout.write("\n".join(out) + "\n")
