import sys
d = sys.stdin.buffer.read().split()
out = []
i = 0
while i + 1 < len(d):
    I = int(d[i]); W = int(d[i+1]); i += 2
    if I == -1 and W == -1:
        break
    out.append("Y" if I * 37 == W * 1000 else "N")
sys.stdout.write("\n".join(out) + "\n")
