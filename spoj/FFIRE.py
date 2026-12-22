import sys
from collections import deque
lines = sys.stdin.read().splitlines()
grid = [list(l.strip()) for l in lines if l.strip() != ''][:10]
R = len(grid); C = max(len(r) for r in grid) if R else 0
dist = [[-1]*C for _ in range(R)]
dq = deque()
for i in range(R):
    for j in range(len(grid[i])):
        if grid[i][j] == 'F':
            dist[i][j] = 0
            dq.append((i, j))
while dq:
    r, c = dq.popleft()
    for dr, dc in ((1,0),(-1,0),(0,1),(0,-1)):
        nr, nc = r+dr, c+dc
        if 0 <= nr < R and 0 <= nc < len(grid[nr]) and grid[nr][nc] in 'TF' and dist[nr][nc] == -1:
            dist[nr][nc] = dist[r][c] + 1
            dq.append((nr, nc))
ans = 0; ok = True
for i in range(R):
    for j in range(len(grid[i])):
        if grid[i][j] in 'TF':
            if dist[i][j] == -1:
                ok = False
            elif dist[i][j] > ans:
                ans = dist[i][j]
print(ans if ok else -1)
