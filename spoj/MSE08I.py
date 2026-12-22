import sys
d = sys.stdin.buffer.read().split()
out = []
i = 0
while i + 1 < len(d):
    N = int(d[i]); C = int(d[i+1]); i += 2
    if N == 0:
        out.append("0")
        continue
    t = C // (2 * N)
    # candidates around vertex; pick best profit T*(C - N*T), tie smaller T
    best_t = 0; best_v = 0
    for cand in (t, t + 1):
        if cand < 0:
            continue
        v = cand * (C - N * cand)
        if v > best_v or (v == best_v and cand < best_t):
            best_v = v; best_t = cand
    out.append(str(best_t))
sys.stdout.write("\n".join(out) + "\n")
