import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0]); p = 1; parity = 0; out = []
for _ in range(n):
    a = int(d[p]); p += 1
    if a % 2 == 0:
        parity ^= 1
    out.append("1" if parity else "2")
sys.stdout.write("\n".join(out) + "\n")
