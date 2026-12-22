import sys
d = sys.stdin.read().split()
i = 0; out = []
while i < len(d):
    n = int(d[i]); i += 1
    if n <= 0:
        break
    arr = d[i:i+n]; i += n
    from collections import Counter
    c = Counter(arr)
    out.append(" ".join(map(str, sorted(c.values(), reverse=True))))
print("\n".join(out))
