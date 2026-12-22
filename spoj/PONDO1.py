import sys
d = sys.stdin.buffer.read().split()
if len(d) < 3: sys.exit()
x = int(d[0]); y = int(d[1]); L = int(d[2])
kP = (L + x - 1)//x
M = (L + y - 1)//y
kU = ((M-1)*y)//x + 1
print("WIN" if kP <= kU else "LOSS")
