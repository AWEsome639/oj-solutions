import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
fibs = [1, 2]
while fibs[-1] <= 10**9:
    fibs.append(fibs[-1] + fibs[-2])
for i in range(1, T+1):
    n = int(d[i])
    rem = n; chosen = []
    for f in reversed(fibs):
        if f <= rem:
            rem -= f; chosen.append(f)
        if rem == 0:
            break
    chosen.reverse()
    out.append(" ".join(map(str, chosen)))
sys.stdout.write("\n".join(out) + "\n")
