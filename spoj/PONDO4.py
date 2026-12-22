import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
n = int(d[0]); cnt = 0
while n > 0:
    if n % 3 == 0:
        n //= 3
    else:
        n -= 1
    cnt += 1
print(cnt)
