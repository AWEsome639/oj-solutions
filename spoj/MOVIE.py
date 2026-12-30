import sys, math
def main():
    data = sys.stdin.read().split()
    if not data: return
    t = int(data[0]); p = 1; out = []
    for _ in range(t):
        n = int(data[p]); k = int(data[p + 1]); p += 2
        if n > k:
            out.append("1/1"); continue
        den = k ** n
        num = den - (k - n + 1) * (k + 1) ** (n - 1)
        g = math.gcd(num, den)
        out.append("%d/%d" % (num // g, den // g))
    sys.stdout.write("\n".join(out) + "\n")
main()
