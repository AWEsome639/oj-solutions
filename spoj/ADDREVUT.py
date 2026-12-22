import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    n = int(d[i])
    cnt = 0
    while True:
        s = str(n)
        if s == s[::-1]:
            break
        n = n + int(s[::-1])
        cnt += 1
    out.append("%d %d" % (cnt, n))
sys.stdout.write("\n".join(out) + "\n")
