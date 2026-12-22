import sys
lines = sys.stdin.read().splitlines()
idx = 0
while idx < len(lines) and lines[idx].strip() == '':
    idx += 1
T = int(lines[idx].strip()); idx += 1
out = []
for _ in range(T):
    while idx < len(lines) and lines[idx].strip() == '':
        idx += 1
    n = int(lines[idx].strip()); idx += 1
    line = lines[idx].rstrip('\r') if idx < len(lines) else ''; idx += 1
    words = line.split()
    ei = -1
    for i, w in enumerate(words):
        if w.strip('#') != '':
            ei = i
            break
    if ei == -1:
        out.append(" ".join(words))
    else:
        res = words[ei+1:] + [words[ei]] + words[:ei]
        out.append(" ".join(res))
sys.stdout.write("\n".join(out) + "\n")
