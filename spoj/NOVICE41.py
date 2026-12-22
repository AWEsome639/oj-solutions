import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    N = int(d[p]); p += 1
    rows = [d[p+i].decode() for i in range(N)]; p += N
    rowc = [0]*N; colc = [0]*N; diag = {}; anti = {}
    ok = True
    for i in range(N):
        for j in range(N):
            if rows[i][j] == '#':
                rowc[i] += 1; colc[j] += 1
                diag[i-j] = diag.get(i-j, 0) + 1
                anti[i+j] = anti.get(i+j, 0) + 1
    for i in range(N):
        if rowc[i] != 1 or colc[i] != 1:
            ok = False
    for k, v in diag.items():
        if v > 1: ok = False
    for k, v in anti.items():
        if v > 1: ok = False
    out.append("YES" if ok else "NO")
sys.stdout.write("\n".join(out) + "\n")
