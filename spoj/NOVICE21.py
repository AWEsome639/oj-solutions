import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    A = int(d[p]); B = int(d[p+1]); N = int(d[p+2]); p += 3
    out.append(str(B//N - (A-1)//N))
sys.stdout.write("\n".join(out) + "\n")
