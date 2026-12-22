import sys
s = sys.stdin.readline().strip()
N = len(s)
def feasible(x):
    if x == 0:
        return True
    idx = 0
    for c in "PANDA":
        need = x
        while idx < N and need > 0:
            if s[idx] == c:
                need -= 1
            idx += 1
        if need > 0:
            return False
    return True
lo, hi = 0, N // 5
while lo < hi:
    mid = (lo + hi + 1) // 2
    if feasible(mid):
        lo = mid
    else:
        hi = mid - 1
print(lo)
