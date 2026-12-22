import sys
lines = sys.stdin.read().splitlines()
i = 0
while i < len(lines) and lines[i].strip() == '':
    i += 1
if i >= len(lines):
    sys.exit()
n = int(lines[i].strip()); i += 1
from collections import Counter
c = Counter()
for k in range(n):
    if i + k < len(lines):
        for ch in lines[i + k]:
            if 'a' <= ch <= 'z':
                c[ch.upper()] += 1
            elif 'A' <= ch <= 'Z':
                c[ch] += 1
order = sorted(c.items(), key=lambda kv: (-kv[1], -ord(kv[0])))
sys.stdout.write("\n".join("%s %d" % (k, v) for k, v in order) + "\n")
