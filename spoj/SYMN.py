import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0])
a = [int(x) for x in d[1:1+n]]
print("Yes" if a == a[::-1] else "No")
