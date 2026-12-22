import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    x = int(d[i]); q, r = divmod(x, 128)
    if q == 0: R, G, B = 255-2*r, 0, 255
    elif q == 1: R, G, B = 0, 2*r, 255
    elif q == 2: R, G, B = 0, 255, 255-2*r
    elif q == 3: R, G, B = 2*r, 255, 0
    elif q == 4: R, G, B = 255, 255-2*r, 0
    else: R, G, B = 255, 0, 2*r
    out.append("#%02X%02X%02X" % (R, G, B))
sys.stdout.write("\n".join(out) + "\n")
