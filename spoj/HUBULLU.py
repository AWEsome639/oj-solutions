import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); out = []
for i in range(t):
    n = int(d[1+2*i]); who = int(d[2+2*i])
    out.append("Airborne wins." if who == 0 else "Pagfloyd wins.")
sys.stdout.write("\n".join(out) + "\n")
