import sys
d = sys.stdin.buffer.read().split()
vals = [int(x) for x in d[:6]]
ok = len(vals) == 6 and all(v % 42 == 0 for v in vals)
print("Yes" if ok else "No")
