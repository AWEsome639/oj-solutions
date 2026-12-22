import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    A = int(d[p]); N = int(d[p+1]); p += 2
    L = 1; cum = 0; pwr = A
    while cum + pwr < N:
        cum += pwr
        pwr *= A
        L += 1
    # N is in length-L block (block values cum+1 .. cum+pwr)
    idx = N - cum - 1
    digits = []
    for _ in range(L):
        digits.append(idx % A)
        idx //= A
    digits.reverse()
    out.append("".join(chr(97 + x) for x in digits))
sys.stdout.write("\n".join(out) + "\n")
