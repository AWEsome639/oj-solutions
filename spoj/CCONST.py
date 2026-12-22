import sys
for s in sys.stdin:
 n=int(s,16) if 'x' in s else int(s,8) if s[0]=='0' else int(s)
 print(n)
