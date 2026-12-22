import sys, time
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
p = 4000000007
E = int(d[0]) % p
r = pow(E, (p + 1)//4, p)
cands = [r, (p - r) % p]
for t in cands:
    if 0 <= t <= 2000000000:
        tm = time.gmtime(t)
        if 1970 <= tm.tm_year <= 2030:
            s = time.strftime("%a %b ", tm) + "%2d" % tm.tm_mday + time.strftime(" %H:%M:%S %Y", tm)
            sys.stdout.write(s + "\n")
            break
