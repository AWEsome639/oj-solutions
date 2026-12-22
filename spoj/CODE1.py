import sys, math
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    Xr = int(d[p]); Xi = int(d[p+1]); Br = int(d[p+2]); Bi = int(d[p+3]); p += 4
    N = Br*Br + Bi*Bi
    xr, xi = Xr, Xi
    digits = []
    ok = True
    steps = 0
    maxdig = 0
    while maxdig*maxdig < N: maxdig += 1
    # digits a in [0, ceil(|B|)-1] with a^2 < N? condition a < |B| => a^2 < N
    while xr != 0 or xi != 0:
        steps += 1
        if steps > 101:
            ok = False; break
        U = xr*Br + xi*Bi
        V = xi*Br - xr*Bi
        found = -1
        # a^2 < N
        a = 0
        # compute max a: largest int with a*a < N
        lim = 0
        while (lim+1)*(lim+1) < N: lim += 1
        for cand in range(0, lim+1):
            if (U - cand*Br) % N == 0 and (V + cand*Bi) % N == 0:
                found = cand; break
        if found < 0:
            ok = False; break
        digits.append(found)
        num_r = U - found*Br
        num_i = V + found*Bi
        xr = num_r // N
        xi = num_i // N
    if not ok:
        out.append("The code cannot be decrypted.")
    else:
        if not digits:
            out.append("0")
        else:
            out.append(",".join(str(x) for x in reversed(digits)))
sys.stdout.write("\n".join(out) + "\n")
