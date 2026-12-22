import sys
lines = sys.stdin.read().splitlines()
idx = 0
while idx < len(lines) and lines[idx].strip() == '':
    idx += 1
if idx >= len(lines):
    sys.exit()
T = int(lines[idx].strip()); idx += 1
out = []
for _ in range(T):
    while idx < len(lines) and lines[idx] == '':
        idx += 1
    text = lines[idx].rstrip('\r') if idx < len(lines) else ''; idx += 1
    search = lines[idx].strip() if idx < len(lines) else ''; idx += 1
    ww = lines[idx].strip() if idx < len(lines) else 'N'; idx += 1
    start_line = lines[idx].strip() if idx < len(lines) else ''
    idx += 1
    try:
        start = int(start_line)
    except Exception:
        start = 0
    ans = -1
    L = len(search)
    for i in range(start, len(text) - L + 1):
        if text[i:i+L] == search:
            if ww == 'Y':
                left_ok = (i == 0 or text[i-1] == ' ')
                right_ok = (i + L == len(text) or text[i+L] == ' ')
                if not (left_ok and right_ok):
                    continue
            ans = i
            break
    out.append(str(ans))
sys.stdout.write("\n".join(out) + "\n")
