import sys
lines = sys.stdin.read().splitlines()
res = []
for i, line in enumerate(lines[:5]):
    if 'FBI' in line:
        res.append(str(i+1))
if res:
    print(" ".join(res))
else:
    print("HE GOT AWAY!")
