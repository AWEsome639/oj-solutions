import sys
d = list(map(int, sys.stdin.read().split()))
l1, r1, l2, r2, k = d[:5]
L = max(l1, l2); R = min(r1, r2)
if L > R:
    print(0)
else:
    ln = R - L + 1
    if L <= k <= R:
        ln -= 1
    print(max(0, ln))
