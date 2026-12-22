import sys, math
d = sys.stdin.buffer.read().split()
if len(d) < 2: sys.exit()
n = int(d[0]); k = int(d[1])
g = math.gcd(n, k)
if g == 1:
    print(n*(n-1)//2)
else:
    print((n//g)*(n - g + 2)//2)
