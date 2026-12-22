import sys
d = sys.stdin.buffer.read().split()
if len(d) < 2: sys.exit()
n = int(d[0]); m = int(d[1])
vals = [float(x) for x in d[2:2+n*m]]
print("%.6f" % (sum(vals)/len(vals)))
