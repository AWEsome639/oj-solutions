import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0]); out = []
for i in range(1, n+1):
    k = int(d[i])
    out.append(str(4*k*k - 3*k))
sys.stdout.write("\n".join(out) + "\n")
