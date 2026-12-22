import sys
from bisect import bisect_right, bisect_left
d = sys.stdin.buffer.read().split()
p = 0; out = []
while p + 1 < len(d):
    N = int(d[p]); M = int(d[p+1]); p += 2
    if N == 0 and M == 0:
        break
    starts = [0]*N; ends = [0]*N
    for i in range(N):
        s = int(d[p]); dd = int(d[p+1]); st = int(d[p+2]); du = int(d[p+3]); p += 4
        starts[i] = st; ends[i] = st + du
    starts.sort(); ends.sort()
    for _ in range(M):
        A = int(d[p]); B = int(d[p+1]); p += 2
        e = A + B
        left = bisect_right(ends, A)       # calls ending <= A
        right = N - bisect_left(starts, e) # calls starting >= e
        out.append(str(N - left - right))
sys.stdout.write("\n".join(out) + "\n")
