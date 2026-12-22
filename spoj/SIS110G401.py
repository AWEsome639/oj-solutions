import sys
d = sys.stdin.buffer.read().split()
out = []
for i in range(0, len(d) - 1, 2):
    out.append(str(int(d[i]) + int(d[i+1])))
sys.stdout.write("\n".join(out) + ("\n" if out else ""))
