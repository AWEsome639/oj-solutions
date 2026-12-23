import sys
DIG = "0123456789ABCDEF"
out = []
for line in sys.stdin.read().splitlines():
    parts = line.split()
    if len(parts) < 3: continue
    num = parts[0]; b1 = int(parts[1]); b2 = int(parts[2])
    val = 0
    for ch in num:
        val = val*b1 + int(ch, 16)
    if val == 0:
        rep = "0"
    else:
        digs = []
        while val > 0:
            digs.append(DIG[val % b2]); val //= b2
        rep = ''.join(reversed(digs))
    if len(rep) > 7:
        out.append("  ERROR")
    else:
        out.append("%7s" % rep)
sys.stdout.write("\n".join(out) + ("\n" if out else ""))
