import sys
d = sys.stdin.buffer.read().split()
out = []
for tok in d:
    n = int(tok)
    if n == 1: out.append("1")
    else: out.append(str(2*n - 2))
sys.stdout.write("\n".join(out) + ("\n" if out else ""))
