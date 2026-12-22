import sys
d = list(map(int, sys.stdin.buffer.read().split()))
if not d:
    sys.exit()
T = d[0]; p = 1
out = []
for _ in range(T):
    g = d[p:p+81]; p += 81
    rows = [0]*9; cols = [0]*9; boxes = [0]*9
    ok = True
    empties = []
    for i in range(9):
        for j in range(9):
            v = g[i*9+j]
            if v:
                bit = 1 << v
                b = (i//3)*3 + j//3
                if (rows[i] & bit) or (cols[j] & bit) or (boxes[b] & bit):
                    ok = False
                rows[i] |= bit; cols[j] |= bit; boxes[b] |= bit
            else:
                empties.append(i*9+j)
    if not ok:
        out.append("No solution")
        continue
    rows_sz = [bin(x).count('1') for x in rows]
    grid = g[:]
    def solve(k):
        if k == len(empties):
            return True
        # choose empty cell with fewest candidates (simple: in order)
        pos = empties[k]
        i, j = divmod(pos, 9)
        b = (i//3)*3 + j//3
        used = rows[i] | cols[j] | boxes[b]
        for v in range(1, 10):
            bit = 1 << v
            if not (used & bit):
                rows[i] |= bit; cols[j] |= bit; boxes[b] |= bit; grid[pos] = v
                if solve(k+1):
                    return True
                rows[i] ^= bit; cols[j] ^= bit; boxes[b] ^= bit; grid[pos] = 0
        return False
    if solve(0):
        for r in range(9):
            out.append(" ".join(str(x) for x in grid[r*9:r*9+9]))
    else:
        out.append("No solution")
sys.stdout.write("\n".join(out) + "\n")
