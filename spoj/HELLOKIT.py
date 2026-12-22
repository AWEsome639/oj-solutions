import sys
lines = sys.stdin.read().splitlines()
out = []
for line in lines:
    if line.strip() == '.':
        break
    if not line.strip():
        continue
    parts = line.split()
    w = parts[0]; n = int(parts[1])
    s = w * n
    L = len(w)
    for k in range(L):
        out.append(s[k:] + s[:k])
sys.stdout.write("\n".join(out) + "\n")
