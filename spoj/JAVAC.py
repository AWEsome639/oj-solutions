import sys, re
out = []
for line in sys.stdin.read().splitlines():
    s = line.strip()
    if not s: continue
    if '_' in s:
        if (not re.fullmatch(r'[a-z]+(_[a-z]+)+', s)):
            out.append("Error!")
        else:
            parts = s.split('_')
            out.append(parts[0] + ''.join(w[0].upper() + w[1:] for w in parts[1:]))
    else:
        if not re.fullmatch(r'[a-z][a-zA-Z]*', s):
            out.append("Error!")
        else:
            res = []
            for ch in s:
                if ch.isupper():
                    res.append('_'); res.append(ch.lower())
                else:
                    res.append(ch)
            out.append(''.join(res))
sys.stdout.write("\n".join(out) + ("\n" if out else ""))
