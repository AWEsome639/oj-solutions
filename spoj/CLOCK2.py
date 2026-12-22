import sys
def roman(s):
    val = {'I':1,'V':5,'X':10}
    total = 0; n = len(s)
    for i, ch in enumerate(s):
        v = val[ch]
        if i+1 < n and val[s[i+1]] > v:
            total -= v
        else:
            total += v
    return total
out = []
k = 0
for line in sys.stdin.read().splitlines():
    s = line.strip()
    if not s:
        continue
    k += 1
    out.append("Case %d: %d" % (k, roman(s)))
sys.stdout.write("\n".join(out) + "\n")
