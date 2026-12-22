import sys
d = list(map(int, sys.stdin.read().split()))
n, b, dd = d[0], d[1], d[2]
s = 0; cnt = 0
for v in d[3:3+n]:
    if v > b:
        continue
    s += v
    if s > dd:
        cnt += 1
        s = 0
print(cnt)
