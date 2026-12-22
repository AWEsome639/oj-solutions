import sys
d = sys.stdin.read().split()
s = sum(int(x) for x in d[:5])
if s % 2 == 0:
    print(s / 2)
else:
    print(s / 5)
