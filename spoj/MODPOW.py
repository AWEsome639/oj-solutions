import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
x = int(d[0]); p = 1; out = []
for _ in range(x):
    A = int(d[p]); B = int(d[p+1]); C = int(d[p+2]); p += 3
    out.append(str(pow(A, B, C)))
sys.stdout.write("\n".join(out) + "\n")
