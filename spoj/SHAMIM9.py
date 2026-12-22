import sys
d = sys.stdin.read().split()
if d:
    last = int(d[0][-1])
    print((9 * last) % 10)
