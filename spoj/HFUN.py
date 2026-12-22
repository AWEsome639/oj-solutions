import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0])
mp = {0: 1, 1: 1, 2: 2, 3: 6, 4: 6, 5: 3}
out = []
for i in range(1, T+1):
    n = int(d[i])
    out.append(str(mp.get(n, 9)))
sys.stdout.write("\n".join(out) + "\n")
