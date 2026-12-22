import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0])
qs = []
for i in range(T):
    qs.append(int(d[1+2*i]) + int(d[2+2*i]))
LIM = max(qs) + 1000
sieve = bytearray([1])*(LIM+1)
sieve[0] = sieve[1] = 0
i = 2
while i*i <= LIM:
    if sieve[i]:
        sieve[i*i:LIM+1:i] = bytearray(len(range(i*i, LIM+1, i)))
    i += 1
out = []
for s in qs:
    c = 1
    while not sieve[s+c]:
        c += 1
    out.append(str(c))
sys.stdout.write("\n".join(out) + "\n")
