import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
t = int(d[0]); out = []
for i in range(1, t+1):
    n = int(d[i])
    if n == 0:
        out.append("0")
    else:
        out.append(str(n.bit_length() + bin(n).count('1') - 2))
sys.stdout.write("\n".join(out) + "\n")
