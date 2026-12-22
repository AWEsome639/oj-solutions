import sys
ones = set(); fives = set()
x = 0
for _ in range(4):
    x = x*10 + 1
    if x <= 1000:
        ones.add(x)
y = 0
for _ in range(4):
    y = y*10 + 5
    if y <= 1000:
        fives.add(y)
sums = set(a+b for a in ones for b in fives)
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    n = int(d[i])
    if n in sums:
        out.append("KAUSHIK")
    elif n in fives:
        out.append("AMIT")
    elif n in ones:
        out.append("TARANI")
    else:
        out.append("NONE")
sys.stdout.write("\n".join(out) + "\n")
