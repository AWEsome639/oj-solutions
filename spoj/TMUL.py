import sys
try:
    sys.set_int_max_str_digits(0)
except Exception:
    pass
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0])
out = []
p = 1
for _ in range(n):
    a = int(d[p]); b = int(d[p+1]); p += 2
    out.append(str(a * b))
sys.stdout.write("\n".join(out) + "\n")
