import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
for _ in range(t):
    n = int(d[p]); p += 1
    table = [None]*101
    for _ in range(n):
        cmd = d[p].decode(); p += 1
        op, key = cmd.split(':', 1)
        h = (19 * sum((i+1)*ord(ch) for i, ch in enumerate(key))) % 101
        if op == 'ADD':
            exists = False
            for j in range(20):
                idx = (h + j*j + 23*j) % 101
                if table[idx] == key:
                    exists = True; break
            if not exists:
                for j in range(20):
                    idx = (h + j*j + 23*j) % 101
                    if table[idx] is None:
                        table[idx] = key; break
        elif op == 'DEL':
            for j in range(20):
                idx = (h + j*j + 23*j) % 101
                if table[idx] == key:
                    table[idx] = None; break
    keys = [(i, table[i]) for i in range(101) if table[i] is not None]
    out.append(str(len(keys)))
    for i, k in keys:
        out.append("%d:%s" % (i, k))
sys.stdout.write("\n".join(out) + "\n")
