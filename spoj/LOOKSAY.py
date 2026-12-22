import sys
d = sys.stdin.read().split()
if not d:
    sys.exit()
T = int(d[0]); idx = 1; out = []
for _ in range(T):
    s = d[idx]; idx += 1
    res = []
    i = 0; n = len(s)
    while i < n:
        j = i
        while j < n and s[j] == s[i]:
            j += 1
        res.append(str(j - i))
        res.append(s[i])
        i = j
    out.append("".join(res))
sys.stdout.write("\n".join(out) + "\n")
