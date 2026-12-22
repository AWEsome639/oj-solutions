import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    n = int(d[p]); p += 1
    vals = [int(x) for x in d[p:p+n]]; p += n
    out.append(str(sum(vals)//n))
sys.stdout.write("\n".join(out) + "\n")
