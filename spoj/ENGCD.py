import sys, math
d = sys.stdin.read().split()
x = int(d[0]); y = int(d[1])
print(math.gcd(abs(x), abs(y)))
