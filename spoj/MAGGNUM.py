import sys
s = sys.stdin.read().strip()
if not s:
    print(0)
else:
    lis = eval(s)
    print(max(lis) if lis else 0)
