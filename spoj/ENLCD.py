import sys, math
d = sys.stdin.read().split()
x = abs(int(d[0])); y = abs(int(d[1]))
print(x // math.gcd(x, y) * y)
