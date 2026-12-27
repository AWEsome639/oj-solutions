import sys
s = sys.stdin.readline()
if s.endswith('\n'):
    s = s[:-1]
if s.endswith('\r'):
    s = s[:-1]
print(s.upper())
