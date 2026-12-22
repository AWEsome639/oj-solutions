import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0]); p = 1; total = 0
bounds = [100, 900, 2500, 4900, 8100, 12100, 16900, 22500, 28900, 36100]
scores = [10, 9, 8, 7, 6, 5, 4, 3, 2, 1]
for _ in range(n):
    x = int(d[p]); y = int(d[p+1]); p += 2
    d2 = x*x + y*y
    sc = 0
    for b, s in zip(bounds, scores):
        if d2 <= b:
            sc = s; break
    total += sc
print(total)
