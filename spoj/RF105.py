import sys
lines = sys.stdin.read().splitlines()
lines = [l.strip() for l in lines if l.strip() != '']
if len(lines) < 2:
    sys.exit()
a = lines[0].split(); k = int(a[0]); A = set(a[1:1+k])
b = lines[1].split(); m = int(b[0]); B = set(b[1:1+m])
res = sorted((A - B) | (B - A))
sys.stdout.write(" ".join(res) + "\n")
