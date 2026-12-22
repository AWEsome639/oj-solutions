import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    n = int(d[i])
    cnt = 0
    while n > 0:
        if n & 1:
            n -= 1
        else:
            n //= 2
        cnt += 1
    out.append("Aayush" if cnt % 2 == 1 else "Akash")
sys.stdout.write("\n".join(out) + "\n")
