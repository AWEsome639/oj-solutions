import sys
d = sys.stdin.buffer.read().split()
out = []
i = 0
while i + 2 < len(d):
    a = int(d[i]); b = int(d[i+1]); c = int(d[i+2]); i += 3
    if a == 0 and b == 0 and c == 0:
        break
    a, b, c = sorted((a, b, c))
    out.append("right" if a*a + b*b == c*c else "wrong")
sys.stdout.write("\n".join(out) + "\n")
