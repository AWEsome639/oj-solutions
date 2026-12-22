import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    a = int(d[p]); b = int(d[p+1]); p += 2
    num = (a - b) * 20
    den = 19
    new = (2*num + den) // (2*den)
    if new > a:
        out.append("profit")
    elif new < a:
        out.append("loss")
    else:
        out.append("same")
sys.stdout.write("\n".join(out) + "\n")
