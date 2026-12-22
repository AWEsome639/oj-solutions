import sys
def solve(grid):
    g = [list(map(int, list(r))) for r in grid]
    rows = [0]*9; cols = [0]*9; boxes = [0]*9
    empties = []
    for i in range(9):
        for j in range(9):
            v = g[i][j]
            if v:
                bit = 1 << v
                b = (i//3)*3 + j//3
                rows[i] |= bit; cols[j] |= bit; boxes[b] |= bit
            else:
                empties.append((i, j))
    n = len(empties)
    def dfs(k):
        if k == n:
            return True
        i, j = empties[k]
        b = (i//3)*3 + j//3
        used = rows[i] | cols[j] | boxes[b]
        for v in range(1, 10):
            bit = 1 << v
            if not (used & bit):
                rows[i] |= bit; cols[j] |= bit; boxes[b] |= bit; g[i][j] = v
                if dfs(k+1):
                    return True
                rows[i] ^= bit; cols[j] ^= bit; boxes[b] ^= bit; g[i][j] = 0
        return False
    dfs(0)
    return ["".join(str(x) for x in row) for row in g]
def main():
    lines = sys.stdin.read().splitlines()
    idx = 0
    while idx < len(lines) and lines[idx].strip() == '':
        idx += 1
    if idx >= len(lines): return
    T = int(lines[idx].strip()); idx += 1
    blocks = []
    for _ in range(T):
        while idx < len(lines) and not lines[idx].strip().startswith('Grid'):
            idx += 1
        label = lines[idx].strip(); idx += 1
        grid = []
        while len(grid) < 9 and idx < len(lines):
            s = lines[idx].strip(); idx += 1
            if len(s) == 9 and all(ch.isdigit() for ch in s):
                grid.append(s)
        sol = solve(grid)
        blocks.append(label + "\n" + "\n".join(sol))
    sys.stdout.write("\n\n".join(blocks) + "\n")
main()
