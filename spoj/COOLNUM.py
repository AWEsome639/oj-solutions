import sys
d = sys.stdin.buffer.read().split()
if len(d) < 2:
    sys.exit()
a = int(d[0]); b = int(d[1])
def sixth(x):
    if x <= 0:
        return 0
    r = int(round(x ** (1.0/6.0)))
    while (r+1)**6 <= x:
        r += 1
    while r**6 > x:
        r -= 1
    return r
print(sixth(b) - sixth(a-1))
