import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    A = int(d[p]); B = int(d[p+1]); p += 2
    out.append(str((A ^ B).bit_count()))
sys.stdout.write("\n".join(out) + "\n")
