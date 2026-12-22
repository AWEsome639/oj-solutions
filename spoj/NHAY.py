import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
p = 0; out = []
while p + 2 < len(d):
    n = int(d[p]); pat = d[p+1]; text = d[p+2]; p += 3
    pos = []
    start = 0
    while True:
        i = text.find(pat, start)
        if i < 0: break
        pos.append(bytes(str(i), 'ascii'))
        start = i + 1
    out.append(b"\n".join(pos) + b"\n")
sys.stdout.buffer.write(b"".join(out))
