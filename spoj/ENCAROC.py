import sys
s = sys.stdin.readline().rstrip('\r\n')
c = sys.stdin.readline().rstrip('\r\n')
print(s.count(c[0]) if c else 0)
