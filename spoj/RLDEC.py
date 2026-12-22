import sys
lines = sys.stdin.read().splitlines()
if not lines:
    sys.exit()
T = int(lines[0].strip())
out = []
idx = 1
for _ in range(T):
    s = lines[idx] if idx < len(lines) else ''
    idx += 1
    if s.endswith('\r'):
        s = s[:-1]
    res = []
    i = 0; n = len(s)
    while i < n:
        c = s[i]
        if '2' <= c <= '9':
            if i + 1 < n:
                res.append(s[i+1] * (ord(c) - 48))
            i += 2
        elif c == '1':
            i += 1
            while i < n:
                if s[i] == '1':
                    if i + 1 < n and s[i+1] == '1':
                        res.append('1'); i += 2
                    else:
                        i += 1; break
                else:
                    res.append(s[i]); i += 1
        else:
            res.append(c); i += 1
    out.append(''.join(res))
sys.stdout.write('\n'.join(out) + '\n')
