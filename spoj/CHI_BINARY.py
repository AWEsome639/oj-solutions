import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0], 2); p = 1; out = []
for _ in range(T):
    op = int(d[p], 2); A = int(d[p+1], 2); B = int(d[p+2], 2); p += 3
    if op == 0:
        out.append("1" if A > B else "0")
    elif op == 1:
        out.append(format(A + B, 'b'))
    elif op == 2:
        if A >= B:
            out.append(format(A - B, 'b'))
        else:
            mx = max(A, B)
            A2 = A + (1 << mx.bit_length())
            out.append(format(A2 - B, 'b'))
    elif op == 3:
        out.append(format(A * B, 'b'))
    else:
        if B == 0:
            out.append("0 0")
        else:
            out.append(format(A // B, 'b') + " " + format(A % B, 'b'))
sys.stdout.write("\n".join(out) + "\n")
