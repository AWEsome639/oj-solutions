import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    S = int(d[p]); R = int(d[p+1]); N = int(d[p+2]); p += 3
    if N == 0:
        a = 2
    elif N == 1:
        a = S
    else:
        a0, a1 = 2, S
        for _k in range(2, N+1):
            a0, a1 = a1, S*a1 - R*a0
        a = a1
    out.append(str(a))
sys.stdout.write("\n".join(out) + "\n")
