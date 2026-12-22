import sys
d = sys.stdin.buffer.read().split()
out = []
i = 0
while i + 1 < len(d):
    out.append(str(int(d[i]) + int(d[i+1])))
    i += 2
sys.stdout.write("\n".join(out) + "\n")
