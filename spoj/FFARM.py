import sys
def ispal(x):
    s = str(x)
    return s == s[::-1]
d = sys.stdin.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    A = int(d[p]); B = int(d[p+1]); L = int(d[p+2]); p += 3
    P = [x for x in range(A, B+1) if ispal(x)]
    if not P:
        out.append("Barren Land.")
        continue
    best = None
    k = len(P)
    for i in range(k):
        for j in range(i, k):
            ln = P[j] - P[i] + 1
            if ln > L:
                break
            cnt = j - i + 1
            key = (-cnt, ln, P[i])
            if best is None or key < best[0]:
                best = (key, P[i], P[j])
    out.append("%d %d" % (best[1], best[2]))
sys.stdout.write("\n".join(out) + "\n")
