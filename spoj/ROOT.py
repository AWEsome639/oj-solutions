import sys

def solve(a, b):
    if b == 0:
        return "Invalid Input!!!"
    if a == 0:
        return "0.0"
    q, r = divmod(a, b)
    if r == 0:
        return str(q) + ".0"
    seen = {}
    frac = []
    while r != 0 and r not in seen:
        seen[r] = len(frac)
        r *= 10
        frac.append(chr(48 + r // b))
        r %= b
    if r == 0:
        return str(q) + "." + "".join(frac)
    k = seen[r]
    return str(q) + "." + "".join(frac[:k]) + "(" + "".join(frac[k:]) + ")"

d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    a = int(d[p]); b = int(d[p+1]); p += 2
    out.append(solve(a, b))
sys.stdout.write("\n".join(out) + "\n")
