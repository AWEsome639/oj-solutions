import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0])
pts = [(int(d[1+2*i]), int(d[2+2*i])) for i in range(n)]
s = 0
for i in range(n):
    x1, y1 = pts[i]
    x2, y2 = pts[(i+1) % n]
    s += x1*y2 - x2*y1
s = abs(s)
print((s + 1) // 2)
