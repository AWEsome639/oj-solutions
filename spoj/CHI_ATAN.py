import sys, mpmath as mp
mp.mp.dps = 260
def fmt(v):
    if v == 0: return "0"
    sign = '-' if v < 0 else ''
    a = abs(v)
    e = int(mp.floor(mp.log10(a)))
    ip = int(mp.floor(a * mp.power(10, 100 - e)))
    s = str(ip)
    while len(s) < 101: s += '0'
    if len(s) > 101: s = s[:101]
    s = s.rstrip('0') or '0'
    return sign + s
d = sys.stdin.buffer.read().split()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    x = mp.mpf(d[p].decode()); p += 1
    out.append(fmt(mp.atan(x)))
sys.stdout.write("\n".join(out) + "\n")
