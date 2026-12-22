import sys
sys.setrecursionlimit(100000)
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
def solve(s):
    cuts = 0; maxd = -1; ans = 0
    def dfs(i, depth):
        nonlocal cuts, maxd, ans
        if s[i] == '0':
            if depth > maxd:
                maxd = depth; ans = cuts
            return i + 1
        cuts += 1
        i = dfs(i + 1, depth + 1)
        i = dfs(i, depth + 1)
        return i
    dfs(0, 0)
    return ans
p = 0; out = []; cases = 0
while p + 1 < len(d) and cases < 10:
    n = int(d[p]); s = d[p+1].decode(); p += 2; cases += 1
    out.append(str(solve(s)))
sys.stdout.write("\n".join(out) + "\n")
