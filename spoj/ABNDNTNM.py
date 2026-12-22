import sys, math
d = sys.stdin.buffer.read().split()
if len(d) < 2:
    sys.exit()
M = int(d[0]); N = int(d[1])
if M > N:
    M, N = N, M
if N < 12:
    print(0); sys.exit()
L = N - M + 1
# sieve primes up to sqrt(N)
limit = int(math.isqrt(N)) + 1
sieve = bytearray([1])*(limit+1)
sieve[0:2] = b'\x00\x00'
for i in range(2, int(math.isqrt(limit))+1):
    if sieve[i]:
        sieve[i*i:limit+1:i] = bytearray(len(range(i*i, limit+1, i)))
primes = [i for i in range(2, limit+1) if sieve[i]]
rem = [M + i for i in range(L)]
sig = [1]*L
for p in primes:
    start = ((M + p - 1)//p)*p
    for v in range(start, N+1, p):
        idx = v - M
        r = rem[idx]
        if r % p == 0:
            term = 1
            pe = 1
            while r % p == 0:
                r //= p
                pe *= p
                term += pe
            rem[idx] = r
            sig[idx] *= term
cnt = 0
for i in range(L):
    n = M + i
    s = sig[i] * ((rem[i] + 1) if rem[i] > 1 else 1)
    if s > 2*n:
        cnt += 1
print(cnt)
