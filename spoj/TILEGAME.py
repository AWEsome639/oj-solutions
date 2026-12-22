import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0])
fib = [0, 1, 1]
for i in range(3, 100):
    fib.append(fib[-1] + fib[-2])
out = []
for i in range(1, t+1):
    n = int(d[i])
    out.append(str(fib[n+1]))
sys.stdout.write("\n".join(out) + "\n")
