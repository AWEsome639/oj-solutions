import sys, math
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    k = int(d[i])
    # smallest d with d(d+1)/2 >= k
    ddiag = (math.isqrt(8*k - 7) + 1)//2
    while ddiag*(ddiag+1)//2 < k: ddiag += 1
    while ddiag > 1 and (ddiag-1)*ddiag//2 >= k: ddiag -= 1
    prev = (ddiag-1)*ddiag//2
    r = k - prev
    if ddiag % 2 == 1:
        p = ddiag - r + 1; q = r
    else:
        p = r; q = ddiag - r + 1
    out.append("TERMINO %d ES %d/%d" % (k, p, q))
sys.stdout.write("\n".join(out) + "\n")
