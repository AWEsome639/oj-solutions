import sys
d = sys.stdin.read().split()
if not d:
    sys.exit()
n = int(d[0])
parts = []
for i in range(1, n+1):
    parts.append("I " + ("hate" if i % 2 == 1 else "love") + (" it" if i == n else " that "))
print("".join(parts))
