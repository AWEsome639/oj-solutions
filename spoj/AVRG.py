import sys
d = sys.stdin.read().split()
out = []
i = 0
while i + 5 < len(d):
    s = sum(float(x) for x in d[i:i+6]); i += 6
    out.append("%.1f" % (s / 6.0))
sys.stdout.write("\n".join(out) + ("\n" if out else ""))
