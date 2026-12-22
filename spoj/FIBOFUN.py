import sys
def mm(A, B, M):
    return [[sum(A[i][k]*B[k][j] for k in range(3)) % M for j in range(3)] for i in range(3)]
def mv(A, v, M):
    return [sum(A[i][k]*v[k] for k in range(3)) % M for i in range(3)]
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    a = int(d[p]); b = int(d[p+1]); n = int(d[p+2]); M = int(d[p+3]); p += 4
    if M == 1:
        out.append("0"); continue
    if n <= 0:
        out.append("0"); continue
    v = [a % M, b % M, a % M]
    e = n - 1
    P = [[0, 1, 0], [1, 1, 0], [0, 1, 1]]
    while e:
        if e & 1:
            v = mv(P, v, M)
        P = mm(P, P, M)
        e >>= 1
    out.append(str(v[2] % M))
sys.stdout.write("\n".join(out) + "\n")
