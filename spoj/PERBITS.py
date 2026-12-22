import sys
out = []
for line in sys.stdin.read().splitlines():
    parts = line.split()
    if not parts:
        continue
    if len(parts) == 1 and parts[0] == '0':
        break
    if len(parts) < 4:
        continue
    A, B, C, S = map(int, parts[:4])
    seen = set()
    x = S
    o = 0; a = 0xFFFF
    while x not in seen:
        seen.add(x)
        o |= x; a &= x
        x = (A * x + B) % C
    res = []
    for b in range(15, -1, -1):
        if (a >> b) & 1:
            res.append('1')
        elif not ((o >> b) & 1):
            res.append('0')
        else:
            res.append('?')
    out.append(''.join(res))
sys.stdout.write('\n'.join(out) + '\n')
