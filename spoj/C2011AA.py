import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
T = int(d[0]); p = 1; out = []
for _ in range(T):
    n = int(d[p]); p += 1
    arr = [int(x) for x in d[p:p+n]]; p += n
    ok = all(arr[i] <= arr[i+1] for i in range(n-1))
    out.append("PASS" if ok else "FAIL")
sys.stdout.write("\n".join(out) + "\n")
