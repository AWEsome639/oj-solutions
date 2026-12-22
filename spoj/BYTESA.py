import sys
out = []
for line in sys.stdin.read().splitlines():
    s = line.rstrip('\r')
    if s.strip() == 'END':
        break
    seen = set(); ok = True
    for ch in s:
        if ch == ' ':
            continue
        if ch in seen:
            ok = False; break
        seen.add(ch)
    if ok:
        out.append(s)
sys.stdout.write("\n".join(out) + "\n")
