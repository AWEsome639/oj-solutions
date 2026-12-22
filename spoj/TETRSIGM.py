import sys, re
lines = sys.stdin.read().splitlines()
idx = 0
while idx < len(lines) and lines[idx].strip() == '':
    idx += 1
if idx >= len(lines):
    sys.exit()
T = int(lines[idx].strip()); idx += 1
out = []
for k in range(1, T+1):
    line = lines[idx].strip() if idx < len(lines) else ''; idx += 1
    j = line.find('://')
    rest = line[j+3:] if j >= 0 else line
    m = re.match(r'[^/:?#]*', rest)
    dom = m.group(0) if m else ''
    out.append("Case #%d: %s" % (k, dom))
sys.stdout.write("\n".join(out) + "\n")
