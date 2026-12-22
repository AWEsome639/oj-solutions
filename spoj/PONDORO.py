import sys
d = sys.stdin.buffer.read().split()
if len(d) < 3: sys.exit()
n = int(d[0]); m = int(d[1])
s = d[2].decode()
lens = sorted(int(x) for x in d[3:3+m])
def f(L):
    cur = 0
    for i in range(L):
        if s[i] == 'R': cur += 1
    best = cur
    for i in range(L, n):
        if s[i] == 'R': cur += 1
        if s[i-L] == 'R': cur -= 1
        if cur > best: best = cur
    return best
W = f(lens[-1])
lo, hi = 0, len(lens)-1
while lo < hi:
    mid = (lo + hi)//2
    if f(lens[mid]) >= W: hi = mid
    else: lo = mid + 1
print(lens[lo])
