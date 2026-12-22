import sys
from itertools import permutations
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
out = []
i = 0
while i + 2 < len(d):
    vals = [int(d[i]), int(d[i+1]), int(d[i+2])]; i += 3
    best = max(x*y + z for x, y, z in permutations(vals))
    out.append(str(best))
sys.stdout.write("\n".join(out) + "\n")
