import sys
out = []
for line in sys.stdin.read().splitlines():
    s = line.strip()
    if not s:
        continue
    if s == '-1':
        break
    parts = s.split()
    n = int(parts[0]); notes = parts[1] if len(parts) > 1 else ''
    picked = [notes[i-1] for i in range(1, len(notes)+1) if i % n == 0]
    kept = [ch for idx, ch in enumerate(picked, start=1) if idx % n != 0]
    out.append("".join(kept))
sys.stdout.write("\n".join(out) + "\n")
