import sys, math
d = sys.stdin.buffer.read().split()
out = []
for tok in d:
    n = int(tok)
    if n == 0:
        break
    out.append(str(math.comb(n, 9) if n >= 9 else 0))
sys.stdout.write("\n".join(out) + "\n")
