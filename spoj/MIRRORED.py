import sys
lines = sys.stdin.read().splitlines()
out = ["Ready"]
mir = {('b','d'), ('d','b'), ('p','q'), ('q','p')}
for line in lines:
    s = line.rstrip('\r')
    if s == '  ':
        break
    if len(s) != 2:
        continue
    if (s[0], s[1]) in mir:
        out.append("Mirrored pair")
    else:
        out.append("Ordinary pair")
sys.stdout.write('\n'.join(out) + '\n')
