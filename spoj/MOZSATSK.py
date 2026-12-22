import sys
from collections import deque
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
s = d[0].decode()
n = len(s)
digs = [ord(c) - 48 for c in s]
if n == 1:
    print("yes"); print(0); sys.exit()
dist = [-1]*n
dist[0] = 0
dq = deque([0])
while dq:
    p = dq.popleft()
    if p == n-1:
        break
    dp = dist[p]
    for step in (-2, -1, 1, 2):
        q = p + step
        if 0 <= q < n and dist[q] == -1:
            diff = abs(digs[q] - digs[p])
            if diff == 0 or diff == 1 or diff == 9:
                dist[q] = dp + 1
                dq.append(q)
if dist[n-1] == -1:
    print("no")
else:
    print("yes"); print(dist[n-1])
