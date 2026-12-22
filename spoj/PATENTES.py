import sys
from itertools import combinations
letters = [''.join(c) for c in combinations('ABCDEFGHIJKLMNOPQRSTUVWXYZ', 3)]
digits = [''.join(c) for c in combinations('0123456789', 3)]
total = len(letters) * len(digits)
d = sys.stdin.buffer.read().split()
out = []
for tok in d:
    n = int(tok)
    if n == 0:
        break
    if n < 1 or n > total:
        out.append("No Existe!")
    else:
        idx = n - 1
        li = idx // len(digits)
        di = idx % len(digits)
        out.append(letters[li] + digits[di])
sys.stdout.write("\n".join(out) + "\n")
