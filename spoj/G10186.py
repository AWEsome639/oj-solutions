import sys
def isp(x):
    if x < 2:
        return False
    d = 2
    while d*d <= x:
        if x % d == 0:
            return False
        d += 1
    return True
tok = sys.stdin.read().split()
n = int(tok[0])
names = tok[1:1+n]
nums = list(map(int, tok[1+n:1+2*n]))
W = int(tok[1+2*n])
adj = []
for i in range(n):
    nx = 0
    if n >= 2:
        nx = nums[n-2] if i == n-1 else nums[i+1]
    v = nums[i] + nx if isp(nums[i]) else nums[i] - nx
    adj.append(abs(v))
best = -1
for i in range(n):
    if best < 0 or abs(adj[i]-W) < abs(adj[best]-W):
        best = i
print(names[best], nums[best])
