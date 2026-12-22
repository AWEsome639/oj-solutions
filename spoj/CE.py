import sys
lines = [l for l in sys.stdin.read().splitlines() if l.strip() != '']
out = []
for line in lines:
    s = line.strip()
    idx = -1
    for i, ch in enumerate(s):
        if ch in '+-*':
            idx = i; break
    a = int(s[:idx]); op = s[idx]; b = int(s[idx+1:])
    if op == '+':
        r = a + b
    elif op == '-':
        r = a - b
    else:
        r = a * b
    out.append(str(r))
sys.stdout.write("\n".join(out) + "\n")
