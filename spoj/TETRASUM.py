import sys
MOD = 1000000007
def matmul(A, B):
    n = len(A); m = len(B[0]); k = len(B)
    C = [[0]*m for _ in range(n)]
    for i in range(n):
        Ai = A[i]
        for t in range(k):
            a = Ai[t]
            if a:
                Bt = B[t]
                for j in range(m):
                    C[i][j] = (C[i][j] + a*Bt[j]) % MOD
    return C
M = [[0]*5 for _ in range(5)]
M[0][1] = 1; M[1][2] = 1; M[2][3] = 1
M[3][0] = 1; M[3][1] = 1; M[3][2] = 1; M[3][3] = 1
M[4][1] = 1; M[4][4] = 1
P = [M]
for _ in range(31):
    P.append(matmul(P[-1], P[-1]))
def prefix(n):
    if n < 0:
        return 0
    v = [0, 0, 0, 1, 0]
    b = 0
    while n:
        if n & 1:
            mat = P[b]
            nv = [0]*5
            for i in range(5):
                row = mat[i]
                s = 0
                for j in range(5):
                    s += row[j] * v[j]
                nv[i] = s % MOD
            v = nv
        n >>= 1
        b += 1
    return v[4]
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    m = int(d[p]); n = int(d[p+1]); p += 2
    out.append(str((prefix(n) - prefix(m-1)) % MOD))
sys.stdout.write("\n".join(out) + "\n")
