import sys
from collections import Counter
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    n = int(d[p]); p += 1
    arr = [int(x) for x in d[p:p+n]]; p += n
    cnt = Counter(arr)
    ok = n >= 2 and all(v <= 2 for v in cnt.values())
    out.append("YES" if ok else "NO")
sys.stdout.write("\n".join(out) + "\n")
