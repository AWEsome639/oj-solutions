import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); qs = [int(x) for x in d[1:1+T]]
need = max(qs) + 1
LIM = 1400000
sieve = bytearray([1])*(LIM+1)
sieve[0] = sieve[1] = 0
i = 2
while i*i <= LIM:
    if sieve[i]:
        sieve[i*i:LIM+1:i] = bytearray(len(range(i*i, LIM+1, i)))
    i += 1
primes = [i for i in range(LIM+1) if sieve[i]]
out = []
for n in qs:
    p = primes[n]
    out.append(str(p*p))
sys.stdout.write("\n".join(out) + "\n")
