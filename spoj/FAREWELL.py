import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
p = 0
n = int(d[p]); p += 1
A = set(d[p:p+n]); p += n
m = int(d[p]); p += 1
B = set(d[p:p+m]); p += m
both = len(A & B)
out = ["Both: %d" % both, "Quadra: %d" % (len(A) - both), "PussyCatSinghal: %d" % (len(B) - both)]
sys.stdout.write("\n".join(out) + "\n")
