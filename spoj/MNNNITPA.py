import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    n = int(d[p]); p += 1
    seen = set()
    for _ in range(n):
        x = int(d[p]); p += 1
        if x in seen:
            out.append("DUPLICATE")
        else:
            seen.add(x)
            out.append("OK")
sys.stdout.write("\n".join(out) + "\n")
