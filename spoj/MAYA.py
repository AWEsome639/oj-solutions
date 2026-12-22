import sys
lines = [l.strip() for l in sys.stdin.read().splitlines()]
lines = [l for l in lines if l != '']
p = 0; out = []
while p < len(lines):
    n = int(lines[p]); p += 1
    if n == 0: break
    digs = []
    for i in range(n):
        line = lines[p]; p += 1
        if 'S' in line:
            digs.append(0)
        else:
            digs.append(line.count('.') + 5*line.count('-'))
    val = 0; mult = 1
    for k in range(n):
        dgt = digs[n-1-k]
        val += dgt * mult
        if k == 0: mult = 20
        elif k == 1: mult = 360
        else: mult *= 20
    out.append(str(val))
sys.stdout.write("\n".join(out) + "\n")
