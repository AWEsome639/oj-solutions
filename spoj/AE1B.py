import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0]); k = int(d[1]); s = int(d[2])
boxes = [int(x) for x in d[3:3+n]]
need = k * s
boxes.sort(reverse=True)
tot = 0; cnt = 0
for b in boxes:
    if tot >= need:
        break
    tot += b; cnt += 1
print(cnt)
