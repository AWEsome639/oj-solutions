import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    x = int(d[p]); n = int(d[p+1]); p += 2
    num = x**n - 1
    den = x - 1
    out.append("%d/%d" % (num, den))
sys.stdout.write("\n".join(out) + "\n")
