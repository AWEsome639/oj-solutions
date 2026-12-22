import sys
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
p = 0; out = []
while p < len(d):
    n = int(d[p]); p += 1
    if n == 0: break
    arr = [int(x) for x in d[p:p+n]]; p += n
    stack = []; nxt = 1
    for x in arr:
        stack.append(x)
        while stack and stack[-1] == nxt:
            stack.pop(); nxt += 1
    out.append("yes" if nxt == n + 1 else "no")
sys.stdout.write("\n".join(out) + "\n")
