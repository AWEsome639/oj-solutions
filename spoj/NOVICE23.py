import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); qs = [int(x) for x in d[1:1+T]]
mx = max(qs) if qs else 0
sieve = bytearray([1])*(mx+1)
if mx >= 0: sieve[0] = 0
if mx >= 1: sieve[1] = 0
i = 2
while i*i <= mx:
    if sieve[i]:
        sieve[i*i:mx+1:i] = bytearray(len(range(i*i, mx+1, i)))
    i += 1
pref = [0]*(mx+1)
c = 0
for i in range(mx+1):
    if sieve[i]: c += 1
    pref[i] = c
out = [str(pref[n]) for n in qs]
sys.stdout.write("\n".join(out) + "\n")
