import sys, re
out = []
for line in sys.stdin.read().splitlines():
    s = line.strip()
    if not s:
        continue
    if s == '0':
        break
    toks = re.findall(r'"([^"]*)"', s)
    if not toks:
        continue
    msg = toks[-1]; words = toks[:-1]
    out.append("true" if all(w in msg for w in words) else "false")
sys.stdout.write("\n".join(out) + "\n")
