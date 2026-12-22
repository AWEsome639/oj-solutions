import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
g = int(d[0]); p = 1; out = []
for k in range(1, g+1):
    n = int(d[p]); p += 1
    bids = [int(x) for x in d[p:p+n]]; p += n
    out.append("Group #%d: %d" % (k, max(bids)))
sys.stdout.write("\n".join(out) + "\n")
