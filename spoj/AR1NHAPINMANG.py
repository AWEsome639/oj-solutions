import sys
d = sys.stdin.buffer.read().split()
if len(d) < 2: sys.exit()
n = int(d[0]); m = int(d[1]); p = 2
out = []
for i in range(n):
    out.append('\t'.join(d[p+j].decode() for j in range(m)))
    p += m
sys.stdout.write('\n'.join(out) + '\n')
