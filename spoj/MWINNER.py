import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    n1 = d[p].decode(); s1 = int(d[p+1]); n2 = d[p+2].decode(); s2 = int(d[p+3]); p += 4
    if s1 == s2:
        out.append("MATCH DRAW")
    elif s1 > s2:
        out.append("%s won by %d runs" % (n1, s1 - s2))
    else:
        out.append("%s won by %d runs" % (n2, s2 - s1))
sys.stdout.write("\n".join(out) + "\n")
