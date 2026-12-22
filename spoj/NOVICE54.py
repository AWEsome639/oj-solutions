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
win = bytearray(mx+1)
for n in range(10, mx+1):
    if sieve[n]:
        continue
    s = str(n)
    for idx in range(len(s)):
        m = int(s[:idx] + s[idx+1:]) if len(s) > 1 else 0
        if m <= mx and not win[m]:
            win[n] = 1
            break
out = ["Aayush" if win[n] else "Akash" for n in qs]
sys.stdout.write("\n".join(out) + "\n")
