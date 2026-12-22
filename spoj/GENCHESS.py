import sys
d = sys.stdin.buffer.read().split()
out = []
for tok in d:
    n = int(tok)
    if n == 0:
        break
    out.append(str(n * n))
sys.stdout.write("\n".join(out) + "\n")
