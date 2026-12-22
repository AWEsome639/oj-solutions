import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    n = int(d[i])
    if n == 1:
        out.append("10")
    else:
        out.append("9" + "0" * (n-1))
sys.stdout.write("\n".join(out) + "\n")
