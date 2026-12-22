import sys
try:
    sys.set_int_max_str_digits(0)
except Exception:
    pass
d = sys.stdin.buffer.read().split()
if len(d) < 2:
    sys.exit()
a = int(d[0]); b = int(d[1])
sys.stdout.write(str(a + b) + "\n")
