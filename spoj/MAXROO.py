import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
n = int(d[0]); days = 0
while n > 0:
    if n == 1:
        n = 0
    else:
        n = (n + 1)//2
    days += 1
print(days)
