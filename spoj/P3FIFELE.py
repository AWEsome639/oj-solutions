import sys
data = sys.stdin.read().strip()
if data:
    lis = eval(data)
    print(lis[4] ** 2 if len(lis) > 4 else 0)
