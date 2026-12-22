import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); out = []
for i in range(1, T+1):
    s = d[i].decode()
    j = 0
    for ch in s:
        if j < 4 and ch == "nemo"[j]:
            j += 1
    out.append("YES" if j == 4 else "NO")
sys.stdout.write("\n".join(out) + "\n")
