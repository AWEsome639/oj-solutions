import sys
tok = sys.stdin.read().split()
i = 0
T = int(tok[i]); i += 1
out = []
for _ in range(T):
    s = int(tok[i]); i += 1
    stars = 0
    for _ in range(s):
        row = tok[i]; i += 1
        stars += row.count('*')
    total = s * s
    if stars == 0:
        out.append("0")
    elif stars == total:
        out.append("1")
    else:
        out.append(str(stars / total))
sys.stdout.write("\n".join(out) + "\n")
