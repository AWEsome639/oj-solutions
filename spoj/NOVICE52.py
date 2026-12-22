import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    s = d[i]
    runs = 1 + sum(1 for j in range(1, len(s)) if s[j] != s[j-1])
    moves = len(s) - runs
    out.append("Aayush" if moves % 2 == 1 else "Akash")
sys.stdout.write("\n".join(out) + "\n")
