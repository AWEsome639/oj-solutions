import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    a = int(d[p]); b = int(d[p+1]); p += 2
    cnt = 0
    while a > 0 and b > 0:
        if a < b:
            a, b = b, a
        cnt += a // b
        a %= b
    out.append(str(cnt))
sys.stdout.write("\n".join(out) + "\n")
