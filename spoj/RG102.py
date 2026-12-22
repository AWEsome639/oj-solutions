import sys
out = []
for tok in sys.stdin.read().split():
    h, m = tok.split(':')
    h = int(h); m = int(m)
    if h == 0 and m == 0:
        break
    out.append(str(1440 - (h * 60 + m)))
print("\n".join(out))
