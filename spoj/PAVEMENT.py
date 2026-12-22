import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0]); p = 1
rows = []
for i in range(n):
    rows.append((int(d[p]), int(d[p+1]), int(d[p+2]))); p += 3
if n < 2:
    print(0); sys.exit()
w = []
for i in range(n-1):
    a = rows[i]; b = rows[i+1]
    left = a[0]+a[1]+b[0]+b[1]
    right = a[1]+a[2]+b[1]+b[2]
    w.append(left if left > right else right)
prev2 = 0; prev1 = 0
for x in w:
    cur = prev1
    cand = prev2 + x
    if cand > cur: cur = cand
    prev2, prev1 = prev1, cur
print(prev1)
