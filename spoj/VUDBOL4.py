import sys
d = sys.stdin.buffer.read().split()
p = 0; out = []
while p < len(d):
    n = int(d[p]); p += 1
    if n == 0:
        break
    for _ in range(n):
        row = d[p].decode(); p += 1
        doubled = ''.join(ch*2 for ch in row)
        out.append(doubled); out.append(doubled)
sys.stdout.write("\n".join(out) + "\n")
