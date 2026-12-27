import sys
try:
    sys.set_int_max_str_digits(0)
except Exception:
    pass
data = sys.stdin.read().split()
if data:
    t = int(data[0])
    out = []
    idx = 1
    for _ in range(t):
        a = int(data[idx]); b = int(data[idx + 1]); idx += 2
        out.append(f"{a // b} {a % b}")
    print("\n".join(out))
