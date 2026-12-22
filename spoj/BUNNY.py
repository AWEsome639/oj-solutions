import sys
from collections import deque
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    N = int(d[p]); M = int(d[p+1]); p += 2
    g = [d[p+i].decode() for i in range(N)]; p += N
    sr = sc = tr = tc = -1
    for i in range(N):
        for j in range(M):
            if g[i][j] == 'M':
                sr, sc = i, j
            elif g[i][j] == '*':
                tr, tc = i, j
    prev = { (sr, sc): None }
    dq = deque([(sr, sc)])
    while dq:
        r, c = dq.popleft()
        if (r, c) == (tr, tc):
            break
        for dr, dc in ((1,0),(-1,0),(0,1),(0,-1)):
            nr, nc = r+dr, c+dc
            if 0 <= nr < N and 0 <= nc < M and g[nr][nc] != 'X' and (nr, nc) not in prev:
                prev[(nr, nc)] = (r, c)
                dq.append((nr, nc))
    path = []
    cur = (tr, tc)
    while cur is not None:
        path.append(cur)
        cur = prev[cur]
    path.reverse()
    decisions = 0
    for idx, (r, c) in enumerate(path[:-1]):
        cnt = 0
        for dr, dc in ((1,0),(-1,0),(0,1),(0,-1)):
            nr, nc = r+dr, c+dc
            if 0 <= nr < N and 0 <= nc < M and g[nr][nc] != 'X':
                cnt += 1
        others = cnt if idx == 0 else cnt - 1
        if others > 1:
            decisions += 1
    out.append(str(decisions))
sys.stdout.write("\n".join(out) + "\n")
