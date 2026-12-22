import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
out = []
for tok in d:
    a = int(tok)
    cnt = 0
    while True:
        cnt += 1
        if a == 1:
            break
        if a % 2 == 0:
            a //= 2
        else:
            a = 3*a + 1
    out.append(str(cnt))
sys.stdout.write("\n".join(out) + "\n")
