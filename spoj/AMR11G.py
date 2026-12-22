import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    s = d[i]
    out.append("You shall not pass!" if b'D' in s else "Possible")
sys.stdout.write("\n".join(out) + "\n")
