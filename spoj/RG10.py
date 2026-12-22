import sys
d = sys.stdin.read().split()
if not d:
    sys.exit()
n = int(d[0])
f = []
x = 2
while x * x <= n:
    while n % x == 0:
        f.append(x); n //= x
    x += 1
if n > 1:
    f.append(n)
print(" x ".join(map(str, f)))
