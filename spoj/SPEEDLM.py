import sys
d = sys.stdin.read().split()
i = 0; out = []
while i < len(d):
    n = int(d[i]); i += 1
    if n == -1:
        break
    total = 0; prev = 0
    for _ in range(n):
        v = int(d[i]); t = int(d[i+1]); i += 2
        total += v * (t - prev)
        prev = t
    out.append("%d miles" % total)
sys.stdout.write("\n".join(out) + "\n")
