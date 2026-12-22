import sys
alt = {'A#': 'Bb', 'Bb': 'A#', 'C#': 'Db', 'Db': 'C#', 'D#': 'Eb', 'Eb': 'D#', 'F#': 'Gb', 'Gb': 'F#', 'G#': 'Ab', 'Ab': 'G#'}
out = []
k = 0
for line in sys.stdin.read().splitlines():
    s = line.strip()
    if not s:
        continue
    parts = s.split()
    if len(parts) < 2:
        continue
    k += 1
    note, ton = parts[0], parts[1]
    if note in alt:
        out.append("Case %d: %s %s" % (k, alt[note], ton))
    else:
        out.append("Case %d: UNIQUE" % k)
sys.stdout.write("\n".join(out) + "\n")
