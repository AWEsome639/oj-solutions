import sys
LOG10_2 = 30102999566398119521373889472449
SCALE = 10**32
def e_exponent(a, b):
    E = 0
    while True:
        q, r = divmod(b, a)
        E += q - 1
        if r == 0:
            return E
        b, a = a, r
def digits_pow2(e):
    return (e * LOG10_2)//SCALE + 1
def first_wins(a, b):
    neg = False
    while True:
        if a == b: return not neg
        q, r = divmod(b, a)
        if r == 0 or q >= 2: return not neg
        neg = not neg
        a, b = r, a
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    a = int(d[p]); b = int(d[p+1]); p += 2
    if a > b: a, b = b, a
    if a == b:
        T = 1; W = 1; win = True
    else:
        E = e_exponent(a, b)
        T = digits_pow2(E)
        W = digits_pow2(E-1) if E >= 1 else 1
        win = first_wins(a, b)
    s = "first" if win else "second"
    out.append(str(T + W + len(s)))
sys.stdout.write("\n".join(out) + "\n")
