import sys
d = sys.stdin.buffer.read().split()
if len(d) < 4:
    sys.exit()
p1, s1, s2, p2 = map(int, d[:4])
P = p1 + p2; E = s1 + s2
if P > E:
    ans = "Persepolis"
elif E > P:
    ans = "Esteghlal"
else:
    if p2 > s1:
        ans = "Persepolis"
    elif s1 > p2:
        ans = "Esteghlal"
    else:
        ans = "Penalty"
print(ans)
