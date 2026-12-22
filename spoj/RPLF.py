import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    N = int(d[i])
    total = 9*60 + N
    hh = (total // 60) % 24
    mm = total % 60
    out.append("Scenario #%d: %02d:%02d" % (i, hh, mm))
sys.stdout.write("\n".join(out) + "\n")
