import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
N = int(d[0]); out = []
for i in range(1, N+1):
    s = d[i].decode()
    out.append("Palindromic Name" if s == s[::-1] else "Not Palindromic Name")
sys.stdout.write("\n".join(out) + "\n")
