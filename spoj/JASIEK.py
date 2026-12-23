import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
p = 0; total = len(d); out = []
for _ in range(10):
    if p >= total: break
    if d[p] != b'P': p += 1; continue
    p += 1
    x = 0; y = 0; cross = 0; steps = 0
    while p < total and d[p] != b'K':
        c = d[p]; p += 1
        nx, ny = x, y
        if c == b'N': ny += 1
        elif c == b'S': ny -= 1
        elif c == b'E': nx += 1
        elif c == b'W': nx -= 1
        cross += x*ny - nx*y
        x, y = nx, ny; steps += 1
    if p < total and d[p] == b'K': p += 1
    ans = abs(cross)//2 + steps//2 + 1
    out.append(str(ans))
sys.stdout.write("\n".join(out) + "\n")
