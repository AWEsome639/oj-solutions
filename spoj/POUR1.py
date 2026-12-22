import sys, math
def pour(a, b, c):
    x = a; y = 0; steps = 1
    if x == c or y == c: return steps
    guard = 0
    while guard < 1000000:
        guard += 1
        t = min(x, b - y)
        x -= t; y += t; steps += 1
        if x == c or y == c: return steps
        if x == 0:
            x = a; steps += 1
        if y == b:
            y = 0; steps += 1
        if x == c or y == c: return steps
        if guard > 2*(a+b)+10: return 10**18
    return 10**18
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    a = int(d[p]); b = int(d[p+1]); c = int(d[p+2]); p += 3
    if c == 0:
        ans = 0
    elif c > max(a, b) or c % math.gcd(a, b) != 0:
        ans = -1
    elif c == a or c == b:
        ans = 1
    else:
        r1 = pour(a, b, c)
        r2 = pour(b, a, c)
        ans = min(r1, r2)
        if ans >= 10**18: ans = -1
    out.append(str(ans))
sys.stdout.write("\n".join(out) + "\n")
