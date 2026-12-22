import sys
C = [k if k <= 15 else 30 - k for k in range(30)]
d = list(map(int, sys.stdin.read().split()))
if not d:
    sys.exit()
n = d[0]; a = d[1:1+n]
last = a[-1]
up = False; down = False
for s in range(30):
    if all(C[(s + i) % 30] == a[i] for i in range(n)):
        nv = C[(s + n) % 30]
        if nv > last: up = True
        elif nv < last: down = True
if up and not down:
    print("CRECIENTE")
elif down and not up:
    print("MENGUANTE")
else:
    print(-1)
