import sys
data = sys.stdin.read().split()
if not data:
    sys.exit()
L = int(data[0]); N = int(data[1]); idx = 2
irr = {}
for _ in range(L):
    s = data[idx]; p = data[idx+1]; idx += 2
    irr[s] = p
out = []
V = set('aeiou')
for _ in range(N):
    w = data[idx]; idx += 1
    if w in irr:
        out.append(irr[w])
    elif len(w) >= 2 and w[-1] == 'y' and w[-2] not in V:
        out.append(w[:-1] + 'ies')
    elif w.endswith('o') or w.endswith('s') or w.endswith('ch') or w.endswith('sh') or w.endswith('x'):
        out.append(w + 'es')
    else:
        out.append(w + 's')
sys.stdout.write("\n".join(out) + "\n")
