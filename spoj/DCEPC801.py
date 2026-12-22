import sys
MOD = 86399
def mm(A, B):
    C = [[0]*7 for _ in range(7)]
    for i in range(7):
        Ai = A[i]
        for k in range(7):
            a = Ai[k]
            if a:
                Bk = B[k]
                for j in range(7):
                    C[i][j] = (C[i][j] + a*Bk[j]) % MOD
    return C
base = [[0]*7 for _ in range(7)]
for j in range(7):
    base[0][j] = 1
for i in range(1, 7):
    base[i][i-1] = 1
P = [base]
for _ in range(31):
    P.append(mm(P[-1], P[-1]))
def solve(n):
    if n < 7:
        return 0
    if n == 7:
        return 1
    e = n - 7
    v = [1, 0, 0, 0, 0, 0, 0]
    b = 0
    while e:
        if e & 1:
            mat = P[b]
            nv = [0]*7
            for i in range(7):
                row = mat[i]
                s = 0
                for j in range(7):
                    s += row[j] * v[j]
                nv[i] = s % MOD
            v = nv
        e >>= 1
        b += 1
    return v[0] % MOD
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
n = 0
for i in range(1, T+1):
    if i < len(d):
        n = int(d[i])
    out.append(str(solve(n)))
sys.stdout.write("\n".join(out) + "\n")
