import sys
lines = sys.stdin.read().splitlines()
if len(lines) < 2:
    sys.exit()
s = lines[0].strip(); k = int(lines[1].strip())
n = len(s); L = n * k; pat = "segsi"; cnt = 0
if L >= 5:
    for a in range(n):
        if all(s[(a + j) % n] == pat[j] for j in range(5)):
            if a <= L - 5:
                cnt += (L - 5 - a) // n + 1
print(cnt)
