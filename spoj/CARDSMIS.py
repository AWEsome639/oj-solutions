import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    n = int(d[p]); p += 1
    s = sum(int(x) for x in d[p:p+n-1]); p += n - 1
    out.append(str(n*(n+1)//2 - s))
sys.stdout.write("\n".join(out) + "\n")
