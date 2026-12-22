import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; groups = []
for _ in range(t):
    n = int(d[p]); p += 1
    accts = []
    for _ in range(n):
        accts.append(b' '.join(d[p:p+6]).decode()); p += 6
    accts.sort()
    lines = []
    i = 0
    while i < n:
        j = i + 1
        while j < n and accts[j] == accts[i]: j += 1
        lines.append(accts[i] + " " + str(j-i))
        i = j
    groups.append('\n'.join(lines))
sys.stdout.write('\n\n'.join(groups) + '\n')
