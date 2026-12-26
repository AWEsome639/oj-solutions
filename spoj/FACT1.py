import sys, math, random


def is_prime(n):
    if n < 2:
        return False
    small = (2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37)
    for p in small:
        if n % p == 0:
            return n == p
    d = n - 1
    s = 0
    while d % 2 == 0:
        d //= 2
        s += 1
    bases = [2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37, 41, 43, 47, 53]
    x = n
    rnd = 0
    while rnd < 6:
        rnd += 1
        bases.append(random.randrange(2, n - 1))
    for a in bases:
        if a % n == 0:
            continue
        x = pow(a, d, n)
        if x == 1 or x == n - 1:
            continue
        ok = False
        for _ in range(s - 1):
            x = x * x % n
            if x == n - 1:
                ok = True
                break
        if not ok:
            return False
    return True


def pollard(n):
    if n % 2 == 0:
        return 2
    if n % 3 == 0:
        return 3
    while True:
        y = random.randrange(1, n - 1)
        c = random.randrange(1, n - 1)
        m = 128
        g = 1
        r = 1
        q = 1
        x = ys = 0
        while g == 1:
            x = y
            for _ in range(r):
                y = (y * y + c) % n
            k = 0
            q = 1
            while k < r and g == 1:
                ys = y
                lim = m if m < r - k else r - k
                for _ in range(lim):
                    y = (y * y + c) % n
                    q = q * abs(x - y) % n
                g = math.gcd(q, n)
                k += m
            r <<= 1
        if g == n:
            g = 1
            while g == 1:
                ys = (ys * ys + c) % n
                g = math.gcd(abs(x - ys), n)
        if g != n:
            return g


def factor(n, fac):
    if n == 1:
        return
    if is_prime(n):
        fac.append(n)
        return
    d = pollard(n)
    factor(d, fac)
    factor(n // d, fac)


def main():
    data = sys.stdin.read().split()
    out = []
    for tok in data:
        n = int(tok)
        if n == 0:
            break
        if n == 1:
            out.append('1')
            continue
        fac = []
        factor(n, fac)
        fac.sort()
        parts = []
        i = 0
        while i < len(fac):
            j = i
            while j < len(fac) and fac[j] == fac[i]:
                j += 1
            parts.append(str(fac[i]) + '^' + str(j - i))
            i = j
        out.append(' '.join(parts))
    sys.stdout.write('\n'.join(out) + ('\n' if out else ''))


main()
