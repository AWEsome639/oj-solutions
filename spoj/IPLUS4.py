import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for k in range(1, T+1):
    n = int(d[p]); digit = int(d[p+1]); p += 2
    r = 0
    L = 0
    while True:
        r = (r * 10 + digit) % n
        L += 1
        if r == 0:
            break
    out.append("Case %d: %d" % (k, L))
sys.stdout.write("\n".join(out) + "\n")
