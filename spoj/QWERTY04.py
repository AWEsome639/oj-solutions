import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    n = int(d[p]); s = d[p+1].decode(); p += 2
    out.append('O' if s[0] == 'O' and s[-1] == 'O' else 'X')
sys.stdout.write("\n".join(out) + "\n")
