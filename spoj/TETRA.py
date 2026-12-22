import sys, math
def det5(m):
    n = 5; a = [r[:] for r in m]; det = 1.0
    for i in range(n):
        piv = i; best = abs(a[i][i])
        for r in range(i+1, n):
            if abs(a[r][i]) > best: best = abs(a[r][i]); piv = r
        if best < 1e-18: return 0.0
        if piv != i: a[i], a[piv] = a[piv], a[i]; det = -det
        pv = a[i][i]; det *= pv
        for r in range(i+1, n):
            f = a[r][i]/pv
            if f != 0.0:
                for c in range(i+1, n): a[r][c] -= f*a[i][c]
    return det
def area(a, b, c):
    s = (a+b+c)/2.0
    v = s*(s-a)*(s-b)*(s-c)
    return math.sqrt(v) if v > 0 else 0.0
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    e = [float(d[p+i]) for i in range(6)]; p += 6
    a, b, c, dd, E, f = e
    v = [x*x for x in e]
    M = [[0,1,1,1,1],[1,0,v[0],v[1],v[2]],[1,v[0],0,v[3],v[4]],[1,v[1],v[3],0,v[5]],[1,v[2],v[4],v[5],0]]
    D = det5(M)/288.0
    V = math.sqrt(D) if D > 0 else 0.0
    S = area(a,b,dd) + area(a,c,E) + area(b,c,f) + area(dd,E,f)
    r = 3.0*V/S if S > 0 else 0.0
    out.append("%.4f" % r)
sys.stdout.write("\n".join(out) + "\n")
