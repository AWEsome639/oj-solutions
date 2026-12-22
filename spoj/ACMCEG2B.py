import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
p = 0; n = int(d[0]); p = 1; mp = {}
for _ in range(n):
    a = int(d[p]); b = int(d[p+1]); name = d[p+2].decode(); p += 3
    mp[(a, b)] = name
t = int(d[p]); p += 1; out = []
for _ in range(t):
    a = int(d[p]); b = int(d[p+1]); p += 2
    out.append(mp.get((a, b), ''))
sys.stdout.write("\n".join(out) + "\n")
