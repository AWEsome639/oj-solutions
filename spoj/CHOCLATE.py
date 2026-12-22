import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    A = int(d[p]); B = int(d[p+1]); N = int(d[p+2]); p += 3
    c = N // A
    if c == 0:
        total = 0
    else:
        total = c + (c - 1) // (B - 1)
    out.append(str(total))
sys.stdout.write("\n".join(out) + "\n")
