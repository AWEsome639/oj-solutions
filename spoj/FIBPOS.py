import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
fib = [0, 1, 1]
while fib[-1] <= 2*10**8:
    fib.append(fib[-1] + fib[-2])
for i in range(1, T+1):
    n = int(d[i])
    if n == 1:
        out.append("2.000000")
        continue
    # find k with fib[k] <= n <= fib[k+1]
    k = 1
    while k + 1 < len(fib) and fib[k+1] < n:
        k += 1
    if fib[k] == n:
        out.append("%.6f" % float(k))
    else:
        # n strictly between fib[k] and fib[k+1]
        val = k + (n - fib[k]) / (fib[k+1] - fib[k])
        out.append("%.6f" % val)
sys.stdout.write("\n".join(out) + "\n")
