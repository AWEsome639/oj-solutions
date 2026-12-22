import sys
fib = [0]*60
fib[1] = 1
for i in range(2, 60):
    fib[i] = (fib[i-1] + fib[i-2]) % 10
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    N = int(d[i])
    out.append(str(fib[(N-1) % 60]))
sys.stdout.write("\n".join(out) + "\n")
