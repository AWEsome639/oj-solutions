import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    s = d[i].decode()
    cnt = [0]*10
    for ch in s: cnt[ord(ch)-48] += 1
    best = None
    for e in (0, 5):
        if cnt[e] == 0: continue
        c = cnt[:]; c[e] -= 1
        total = sum(dg*c[dg] for dg in range(10)) + e
        rem = total % 3
        ok = True
        if rem != 0:
            # need remove digits from remaining with sum mod3 == rem
            if rem == 1:
                # one digit from class1 (1,4,7) else two from class2 (2,5,8)
                one = None
                for v in (1, 4, 7):
                    if c[v] > 0: one = v; break
                if one is not None:
                    c[one] -= 1
                else:
                    pick = []
                    for v in (2, 5, 8):
                        while c[v] > 0 and len(pick) < 2:
                            pick.append(v); c[v] -= 1
                    if len(pick) < 2: ok = False
            else:
                one = None
                for v in (2, 5, 8):
                    if c[v] > 0: one = v; break
                if one is not None:
                    c[one] -= 1
                else:
                    pick = []
                    for v in (1, 4, 7):
                        while c[v] > 0 and len(pick) < 2:
                            pick.append(v); c[v] -= 1
                    if len(pick) < 2: ok = False
        if not ok: continue
        digs = ''.join(str(dg)*c[dg] for dg in range(9, -1, -1)) + str(e)
        digs = digs.lstrip('0')
        if digs == '': digs = '0'
        # if stripped all but e=5? e.g. "0005" -> "5", but total sum mod3 was checked before removing? total sum includes digits removed; after stripping leading zeros value unchanged
        if best is None or len(digs) > len(best) or (len(digs) == len(best) and digs > best):
            best = digs
    out.append(best if best is not None else "impossible")
sys.stdout.write("\n".join(out) + "\n")
