import sys, re
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
pat = re.compile(r'^(-?\d+)a(-?\d+)b(-?\d+)$')
for _ in range(T):
    N = int(d[p]); p += 1
    poly = {}
    for _ in range(N):
        cmd = int(d[p]); p += 1
        if cmd == 3:
            terms = [(P, Q, c) for (P, Q), c in poly.items() if c != 0]
            if not terms:
                out.append("0")
            else:
                terms.sort(key=lambda x: (x[0], x[1]))
                parts = []
                for P, Q, c in terms:
                    sign = '+' if c > 0 else '-'
                    mag = abs(c)
                    s = ''
                    if mag != 1:
                        s += str(mag)
                    if P != 0:
                        s += 'a'
                        if P != 1:
                            s += str(P)
                    if Q != 0:
                        s += 'b'
                        if Q != 1:
                            s += str(Q)
                    if not s:
                        s = str(mag)
                    parts.append((sign, s))
                res = ''
                for idx, (sign, s) in enumerate(parts):
                    if idx == 0:
                        res += ('-' if sign == '-' else '') + s
                    else:
                        res += sign + s
                out.append(res)
        else:
            expr = d[p].decode(); p += 1
            m = pat.match(expr)
            C = int(m.group(1)); P = int(m.group(2)); Q = int(m.group(3))
            if cmd == 2: C = -C
            poly[(P, Q)] = poly.get((P, Q), 0) + C
sys.stdout.write("\n".join(out) + "\n")
