import sys
lines = sys.stdin.read().splitlines()
if not lines:
    sys.exit()
idx = 0
while idx < len(lines) and lines[idx].strip() == '':
    idx += 1
if idx >= len(lines):
    sys.exit()
T = int(lines[idx].strip()); idx += 1
out = []
posmap = ['L', 'M', 'R']
for _ in range(T):
    s = lines[idx].strip() if idx < len(lines) else ''
    idx += 1
    pos = 1
    for ch in s:
        if ch == 'L':
            if pos == 0: pos = 1
            elif pos == 1: pos = 0
        elif ch == 'R':
            if pos == 1: pos = 2
            elif pos == 2: pos = 1
        elif ch == 'E':
            if pos == 0: pos = 2
            elif pos == 2: pos = 0
    out.append(posmap[pos])
sys.stdout.write("\n".join(out) + "\n")
