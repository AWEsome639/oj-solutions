import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    x = int(d[p]); y = int(d[p+1]); z = int(d[p+2]); p += 3
    S = x + y + z; mx = max(x, y, z)
    out.append(str(min(S // 3, S - mx)))
sys.stdout.write("\n".join(out) + "\n")
