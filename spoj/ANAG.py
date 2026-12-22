import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    a = d[p]; b = d[p+1]; p += 2
    out.append("YES" if sorted(a) == sorted(b) else "NO")
sys.stdout.write("\n".join(out) + "\n")
