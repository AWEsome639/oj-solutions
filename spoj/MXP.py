import sys, math
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0])
a = [int(x) for x in d[1:1+n]]
b = [int(x) for x in d[1+n:1+2*n]]
best = 0
logs = [b[i] * math.log(a[i]) if a[i] > 0 else float('-inf') for i in range(n)]
for i in range(1, n):
    if logs[i] > logs[best] + 1e-9:
        best = i
    elif abs(logs[i] - logs[best]) <= 1e-9:
        if pow(a[i], b[i]) > pow(a[best], b[best]):
            best = i
print(best + 1)
