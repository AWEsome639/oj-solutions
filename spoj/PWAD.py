import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0])
h = (n - 1) // 2
out = []
for i in range(n):
    k = i if i <= h else n - 1 - i
    line = ' ' * (h - k)
    if i == h:
        line += '*' * n
    else:
        width = 2*k + 1
        arr = [' '] * width
        arr[0] = '*'; arr[k] = '*'; arr[width-1] = '*'
        line += ''.join(arr)
    out.append(line)
sys.stdout.write("\n".join(out) + "\n")
