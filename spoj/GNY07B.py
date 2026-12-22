import sys
d = sys.stdin.read().split()
if not d:
    sys.exit()
T = int(d[0]); idx = 1; out = []
for k in range(1, T+1):
    v = float(d[idx]); u = d[idx+1]; idx += 2
    if u == 'kg':
        nv = v * 2.2046; nu = 'lb'
    elif u == 'lb':
        nv = v * 0.4536; nu = 'kg'
    elif u == 'l':
        nv = v * 0.2642; nu = 'g'
    else:
        nv = v * 3.7854; nu = 'l'
    out.append("%d %.4f %s" % (k, nv, nu))
sys.stdout.write("\n".join(out) + "\n")
