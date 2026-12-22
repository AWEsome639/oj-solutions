import sys, re
pat = re.compile(r'[A-Za-z]+')
out = []
for line in sys.stdin.read().splitlines():
    out.append(str(len(pat.findall(line))))
sys.stdout.write("\n".join(out) + "\n")
