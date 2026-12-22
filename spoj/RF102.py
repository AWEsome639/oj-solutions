import sys, math
out = []
for line in sys.stdin.read().splitlines():
    s = line.strip()
    if not s:
        continue
    if s == '0':
        break
    nums = [int(x.strip()) for x in s.split(',') if x.strip() != '']
    g = 0
    for v in nums:
        g = math.gcd(g, v)
    out.append(str(g))
sys.stdout.write("\n".join(out) + "\n")
