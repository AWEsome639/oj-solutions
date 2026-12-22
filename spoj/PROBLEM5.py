import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    s = d[i].decode()
    a_s, b_s = s.split('-', 1)
    a = int(a_s); b = int(b_s)
    r = a - b
    r_s = str(r)
    bneg = '-' + b_s
    dash = max(len(bneg), len(r_s))
    W = max(len(a_s), dash)
    out.append(a_s.rjust(W))
    out.append(bneg.rjust(W))
    out.append(('-' * dash).rjust(W))
    out.append(r_s.rjust(W))
sys.stdout.write("\n".join(out) + "\n")
