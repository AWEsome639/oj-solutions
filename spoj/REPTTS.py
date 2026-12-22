import sys
def main():
    data = sys.stdin.buffer.read().split()
    if not data:
        return
    n = int(data[0])
    words = [data[i+1].decode() for i in range(n)]
    words.sort(key=len)
    base = words[0]
    others = words[1:]
    L = len(base)
    def ok(length):
        if length == 0:
            return True
        cand = set(base[i:i+length] for i in range(L - length + 1))
        for w in others:
            if len(w) < length:
                return False
            s2 = set(w[i:i+length] for i in range(len(w) - length + 1))
            cand &= s2
            if not cand:
                return False
        return True
    lo, hi = 0, L
    while lo < hi:
        mid = (lo + hi + 1) // 2
        if ok(mid):
            lo = mid
        else:
            hi = mid - 1
    print(lo)
main()
