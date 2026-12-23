import sys
d = sys.stdin.buffer.read().split()
out = []
for tok in d:
    n = int(tok)
    L = 1
    while n != 1:
        if n & 1:
            n = 3*n + 1
        else:
            n //= 2
        L += 1
    out.append(str(L))
sys.stdout.write("\n".join(out) + ("\n" if out else ""))
