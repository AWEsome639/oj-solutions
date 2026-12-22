import sys
d = sys.stdin.read().split()
if not d:
    sys.exit()
t = int(d[0]); idx = 1; out = []
for _ in range(t):
    n = int(d[idx]); idx += 1
    words = d[idx:idx+n]; idx += n
    words.sort()
    out.extend(words)
sys.stdout.write("\n".join(out) + "\n")
