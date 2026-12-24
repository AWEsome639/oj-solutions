import sys, math

CAP = 100000
CAP2 = CAP + 60
LOG2 = math.log(2.0)
TOL = 1e-11


def eval_mod(seq, capbits):
    if not seq:
        return 1
    v = seq[-1]
    for idx in range(len(seq) - 2, -1, -1):
        x = seq[idx]
        if v > 10**9:
            return None
        if v * x.bit_length() > capbits:
            return None
        v = x ** v
        if v.bit_length() > capbits:
            return None
    return v


def ln_side(add, c, V):
    if V is not None and V < 10**280:
        return math.log(add + c * float(V))
    return math.log(c) + math.log(V)


def cmp_expr(addA, cA, seqA, addB, cB, seqB):
    va = eval_mod(seqA, CAP)
    vb = eval_mod(seqB, CAP)
    if va is not None and vb is not None:
        la = ln_side(addA, cA, va)
        lb = ln_side(addB, cB, vb)
        if abs(la - lb) <= TOL * max(1.0, abs(la), abs(lb)):
            return 0
        return 1 if la > lb else -1
    if va is None and vb is not None:
        va2 = eval_mod(seqA, CAP2)
        if va2 is not None:
            la = ln_side(addA, cA, va2)
            lb = ln_side(addB, cB, vb)
            if abs(la - lb) <= TOL * max(1.0, abs(la), abs(lb)):
                return 0
            return 1 if la > lb else -1
        lb = ln_side(addB, cB, vb)
        if math.log(cA) + CAP2 * LOG2 > lb + 1e-6:
            return 1
        return cmp_expr(math.log(cA), math.log(seqA[0]), seqA[1:],
                        math.log(cB), math.log(seqB[0]), seqB[1:])
    if vb is None and va is not None:
        return -cmp_expr(addB, cB, seqB, addA, cA, seqA)
    # both astronomically large: apply ln on both sides and strip one tower layer
    return cmp_expr(math.log(cA), math.log(seqA[0]), seqA[1:],
                    math.log(cB), math.log(seqB[0]), seqB[1:])


def cmp_val(A, B):
    return cmp_expr(0.0, 1.0, A, 0.0, 1.0, B)


def build_best():
    LIMIT = 332
    seqs = []

    def rec(prod, cur):
        if cur:
            seqs.append(tuple(cur))
        for x in range(2, LIMIT // prod + 1):
            rec(prod * x, cur + [x])
    rec(1, [])
    byprod = {}
    for s in seqs:
        p = 1
        for x in s:
            p *= x
        byprod.setdefault(p, []).append(s)
    bestM = {}
    best = None
    for M in range(1, LIMIT + 1):
        for s in byprod.get(M, []):
            if best is None:
                best = s
            else:
                r = cmp_val(s, best)
                if r > 0 or (r == 0 and s < best):
                    best = s
        bestM[M] = best
    return bestM


def budget(B, a):
    p = 0
    cur = 1
    while cur <= B // a:
        cur *= a
        p += 1
    return p


def iroot(B, k):
    if k == 1:
        return B
    lo = 1
    hi = 1 << ((B.bit_length() + k - 1) // k)
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if pow(mid, k) <= B:
            lo = mid
        else:
            hi = mid - 1
    return lo


def solve(B, bestM):
    best = (B,)
    cands = set()
    for M in range(2, 333):
        a = iroot(B, M)
        if a >= 2:
            cands.add(a)
    for a in cands:
        M = budget(B, a)
        if M < 2:
            continue
        seq = (a,) + bestM[M]
        r = cmp_val(seq, best)
        if r > 0 or (r == 0 and seq < best):
            best = seq
    return best


def main():
    bestM = build_best()
    out = []
    for line in sys.stdin:
        line = line.strip()
        if not line:
            continue
        B = int(line)
        seq = solve(B, bestM)
        out.append('^'.join(map(str, seq)))
    sys.stdout.write('\n'.join(out) + ('\n' if out else ''))


if __name__ == '__main__':
    main()
