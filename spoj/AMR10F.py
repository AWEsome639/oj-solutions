import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    N = int(d[p]); A = int(d[p+1]); D = int(d[p+2]); p += 3
    out.append(str(N * (2*A + (N-1)*D) // 2))
sys.stdout.write("\n".join(out) + "\n")
