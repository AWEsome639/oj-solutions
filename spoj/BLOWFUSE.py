import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
p = 0; seq = 0; out = []
while p + 2 < len(d):
    n = int(d[p]); m = int(d[p+1]); c = int(d[p+2]); p += 3
    if n == 0 and m == 0 and c == 0:
        break
    seq += 1
    power = [int(d[p+i]) for i in range(n)]; p += n
    on = [False]*n
    total = 0; mx = 0; blown = False
    for _ in range(m):
        op = int(d[p]) - 1; p += 1
        if on[op]:
            on[op] = False; total -= power[op]
        else:
            on[op] = True; total += power[op]
        if total > mx:
            mx = total
        if total > c:
            blown = True
    out.append("Sequence %d" % seq)
    if blown:
        out.append("Fuse was blown.")
    else:
        out.append("Fuse was not blown.")
        out.append("Maximal power consumption was %d amperes." % mx)
    out.append("")
sys.stdout.write("\n".join(out) + "\n")
