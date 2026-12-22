import sys
lines = sys.stdin.read().splitlines()
idx = 0
while idx < len(lines) and lines[idx].strip() == '':
    idx += 1
T = int(lines[idx].strip()); idx += 1
out = []
name = set("Ducky")
for _ in range(T):
    s = lines[idx].rstrip('\r') if idx < len(lines) else ''
    idx += 1
    found = set(); res = None
    for ch in s:
        if ch in name:
            found.add(ch)
            if len(found) == 5:
                res = "DUCKY IS HERE!"
                break
        elif ch != '.':
            res = "NO DUCKY!"
            break
    if res is None:
        res = "DUCKY IS HERE!" if len(found) == 5 else "NO DUCKY!"
    out.append(res)
sys.stdout.write("\n".join(out) + "\n")
