import sys
from collections import deque
tok = sys.stdin.read().split()
p = 0
T = int(tok[p]); p += 1
out = []
for _ in range(T):
    M = int(tok[p]); N = int(tok[p+1]); p += 2
    g = []
    for i in range(M):
        row = tok[p]; p += 1
        g.append(row)
    vis = [[False]*N for _ in range(M)]
    rooms = 0; stars = 0
    for i in range(M):
        for j in range(N):
            if g[i][j] == '*':
                stars += 1
            if g[i][j] != '#' and not vis[i][j]:
                rooms += 1
                vis[i][j] = True
                dq = deque([(i, j)])
                while dq:
                    x, y = dq.popleft()
                    for dx, dy in ((1,0),(-1,0),(0,1),(0,-1)):
                        nx, ny = x+dx, y+dy
                        if 0 <= nx < M and 0 <= ny < N and not vis[nx][ny] and g[nx][ny] != '#':
                            vis[nx][ny] = True
                            dq.append((nx, ny))
    out.append("%.2f" % (stars / rooms if rooms else 0.0))
sys.stdout.write('\n'.join(out) + '\n')
