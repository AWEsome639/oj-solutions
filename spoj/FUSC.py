import sys
def prune(pairs):
    # keep nondominated (a,b): sort by a desc, keep if b strictly greater than max b seen
    pairs.sort(key=lambda t: (-t[0], -t[1]))
    res = []
    maxb = -1
    for a, b in pairs:
        if b > maxb:
            res.append((a, b))
            maxb = b
    return res
def solve(n):
    bits = bin(n)[2:]
    # tight pair starts (0,1)
    ta, tb = 0, 1
    loose = set()
    for ch in bits:
        nb = int(ch)
        cand = set()
        # from loose states: both bits
        for a, b in loose:
            cand.add((a, a + b))
            cand.add((a + b, b))
        # from tight
        if nb == 1:
            # strict less: put 0 -> M0
            cand.add((ta, ta + tb))
            # equal: put 1 -> M1
            ta, tb = ta + tb, tb
        else:
            # equal: put 0 -> M0
            ta, tb = ta, ta + tb
        loose = set(prune(list(cand)))
    ans = ta
    for a, b in loose:
        if a > ans:
            ans = a
    return ans
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0])
print(solve(n))
