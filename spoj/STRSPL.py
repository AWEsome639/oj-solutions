import sys
data = sys.stdin.buffer.read().split()
s = b''.join(data)
best = 0; cur = 0
for ch in s:
    if ch == 49:
        cur += 1
        if cur > best: best = cur
    else:
        cur = 0
print(best)
