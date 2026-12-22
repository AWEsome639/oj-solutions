import sys
lines = sys.stdin.read().splitlines()
if not lines:
    sys.exit()
idx = 0
while idx < len(lines) and lines[idx].strip() == '':
    idx += 1
T = int(lines[idx].strip()); idx += 1
out = []
for _ in range(T):
    s = lines[idx].rstrip('\r') if idx < len(lines) else ''
    idx += 1
    cnt = s.count(' ')
    out.append(str(pow(26, cnt, 10000007)))
sys.stdout.write("\n".join(out) + "\n")
