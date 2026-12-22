import sys
lines = sys.stdin.read().splitlines()
if not lines:
    sys.exit()
N = int(lines[0].strip())
out = []
for i in range(1, N+1):
    s = lines[i] if i < len(lines) else ''
    if s.endswith('\r'):
        s = s[:-1]
    out.append(s[::-1])
sys.stdout.write("\n".join(out) + "\n")
