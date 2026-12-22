import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    n = int(d[i])
    out.append("YES" if n % 4 in (0, 1) else "NO")
sys.stdout.write("\n".join(out) + "\n")
