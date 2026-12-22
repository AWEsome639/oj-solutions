import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    a = d[p].decode(); b = d[p+1].decode(); p += 2
    out.append(str(sum(1 for x, y in zip(a, b) if x == y)))
sys.stdout.write("\n".join(out) + "\n")
