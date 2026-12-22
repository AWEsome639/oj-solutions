import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    n = int(d[p]); p += 1
    parity = 0
    for _ in range(n):
        parity ^= (int(d[p]) & 1); p += 1
    out.append("Y" if parity == 0 else "N")
sys.stdout.write("\n".join(out) + "\n")
