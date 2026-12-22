import sys, math
FIB = [0, 1, 2, 3, 5, 8, 13, 21, 34, 55]
def count_upto(x):
    if x < 0:
        return 0
    bits = bin(x)[2:]
    nbits = len(bits)
    C = [[0]*(nbits+1) for _ in range(nbits+1)]
    for i in range(nbits+1):
        C[i][0] = 1
        for j in range(1, i+1):
            C[i][j] = C[i-1][j-1] + C[i-1][j]
    ones = 0; total = 0
    for i, ch in enumerate(bits):
        pos = nbits - 1 - i
        if ch == '1':
            for f in FIB:
                k = f - ones
                if 0 <= k <= pos:
                    total += C[pos][k]
            ones += 1
    if ones in FIB:
        total += 1
    return total
d = sys.stdin.buffer.read().split()
out = []
i = 0
while i + 1 < len(d):
    A = int(d[i]); B = int(d[i+1]); i += 2
    out.append(str(count_upto(B) - count_upto(A-1)))
sys.stdout.write("\n".join(out) + "\n")
