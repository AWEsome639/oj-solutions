import sys
data = sys.stdin.read().split()
if not data:
    sys.exit()
i = 0
n = int(data[i]); i += 1
pile = [[k] for k in range(n)]
pos = list(range(n))

def reset(a):
    p = pos[a]
    while pile[p][-1] != a:
        x = pile[p].pop()
        pile[x].append(x)
        pos[x] = x

while i < len(data):
    cmd = data[i]; i += 1
    if cmd == "quit":
        break
    a = int(data[i]); prep = data[i+1]; b = int(data[i+2]); i += 3
    if pos[a] == pos[b]:
        continue
    if cmd == "move":
        reset(a)
        if prep == "onto":
            reset(b)
        pa = pos[a]
        pile[pa].pop()
        pb = pos[b]
        pile[pb].append(a)
        pos[a] = pb
    else:  # pile
        if prep == "onto":
            reset(b)
        pa = pos[a]
        idx = pile[pa].index(a)
        tmp = pile[pa][idx:]
        del pile[pa][idx:]
        pb = pos[b]
        for x in tmp:
            pile[pb].append(x)
            pos[x] = pb

out = []
for k in range(n):
    out.append(str(k) + ":" + "".join(" " + str(x) for x in pile[k]))
sys.stdout.write("\n".join(out) + "\n")
