import sys
def sieve(n):
    bs = bytearray(b'\x01')*(n+1)
    bs[0] = bs[1] = 0
    i = 2
    while i*i <= n:
        if bs[i]:
            bs[i*i:n+1:i] = b'\x00'*(((n - i*i)//i)+1)
        i += 1
    return [i for i in range(2, n+1) if bs[i]]
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
c = int(d[0])
lim = 1000000
primes = sieve(lim)
out = []
for idx in range(1, c+1):
    n = int(d[idx]); temp = n
    if n == 0:
        out.append("Yes"); continue
    ok = True
    for p in primes:
        if p*p > temp: break
        if temp % p == 0:
            cnt = 0
            while temp % p == 0:
                temp //= p; cnt += 1
            if p % 4 == 3 and (cnt & 1):
                ok = False; break
    if ok and temp > 1 and temp % 4 == 3:
        ok = False
    out.append("Yes" if ok else "No")
sys.stdout.write("\n".join(out) + "\n")
