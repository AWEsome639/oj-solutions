import sys
def solve():
    d = sys.stdin.buffer.read().split()
    if not d:
        return
    N = int(d[0])
    if N <= 0:
        print(0); return
    MAXK = 90
    A = [0]*(MAXK+2)   # valid strings length k (no "11")
    B = [0]*(MAXK+2)   # total ones
    A[0] = 1; A[1] = 2; B[0] = 0; B[1] = 1
    for k in range(2, MAXK+1):
        A[k] = A[k-1] + A[k-2]
        B[k] = B[k-1] + A[k-2] + B[k-2]
    def kth(k, q):
        res = []
        r = k
        while r > 0:
            c0 = A[r-1]
            if q < c0:
                res.append('0'); r -= 1
            else:
                q -= c0
                res.append('1'); r -= 1
                if r > 0:
                    res.append('0'); r -= 1
        return ''.join(res)
    def ones_first(k, q):
        total = 0
        while q > 0 and k > 0:
            if k == 1:
                total += max(0, q-1)
                break
            c0 = A[k-1]
            if q <= c0:
                k = k - 1
            else:
                total += B[k-1]
                r = q - c0
                total += r
                q = r
                k = k - 2
        return total
    ones = 0
    L = 1
    rem = N
    while True:
        if L == 1:
            cnt = 1; gone = 1
        else:
            cnt = A[L-2]; gone = L * cnt
        if rem >= gone:
            ones += cnt + (B[L-2] if L >= 2 else 0)
            rem -= gone
            L += 1
        else:
            break
    # partial group L with rem digits
    if rem > 0:
        if L == 1:
            ones += 1
        else:
            k = L - 2
            full = rem // L
            r = rem % L
            ones += full + ones_first(k, full)
            if r >= 1:
                ones += 1
            if r > 2 and k > 0:
                s = kth(k, full)
                ones += s[:r-2].count('1')
    print(ones)
solve()
