import sys
d = sys.stdin.buffer.read().split()
if len(d) < 2: sys.exit()
n = int(d[0]); s = d[1].decode()
bal = 0; best = 0
for i in range(n-1, -1, -1):
    if s[i] == 'u': bal += 1
    else: bal -= 1
    if bal <= 0:
        length = n - i
        if length > best: best = length
print(best)
