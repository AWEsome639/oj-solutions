import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; cases = []
for _ in range(T):
    N = int(d[p]); p += 1
    A = set(d[p:p+N]); p += N
    M = int(d[p]); p += 1
    B = set(d[p:p+M]); p += M
    Q = int(d[p]); p += 1
    qs = d[p:p+Q]; p += Q
    lines = []
    for q in qs:
        ia = q in A; ib = q in B
        if ia and ib:
            lines.append("both")
        elif ia:
            lines.append("1")
        elif ib:
            lines.append("2")
        else:
            lines.append("-1")
    cases.append("\n".join(lines))
sys.stdout.write("\n\n".join(cases) + "\n")
