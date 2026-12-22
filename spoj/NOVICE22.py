import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0])
out = []
for i in range(1, t+1):
    s = d[i] if i < len(d) else b''
    out.append(str(len(set(s))))
sys.stdout.write("\n".join(out) + "\n")
