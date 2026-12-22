import sys
d = sys.stdin.buffer.read().split()
out = []
for tok in d:
    out.append("Yes" if tok[-1:] in (b'0', b'5') else "No")
sys.stdout.write("\n".join(out) + "\n")
