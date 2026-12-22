import sys
d = sys.stdin.read().split()
i = 0
k = int(d[i]); i += 1
A = set(map(int, d[i:i+k])); i += k
m = int(d[i]); i += 1
B = list(map(int, d[i:i+m]))
res = sorted(x for x in B if x in A)
sys.stdout.write(" ".join(map(str, res)) + ("\n" if res else ""))
