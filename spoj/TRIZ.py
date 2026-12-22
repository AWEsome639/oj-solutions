import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
N = int(d[0]); M = int(d[1]); p = 2
g = []
for _ in range(N):
    g.append([d[p+j] for j in range(M)]); p += M
ok = False
for c in range(M):
    for r in range(N-2):
        if g[r][c] == b'0' and g[r+1][c] == b'0' and g[r+2][c] == b'0':
            ok = True
print("Yes" if ok else "No")
