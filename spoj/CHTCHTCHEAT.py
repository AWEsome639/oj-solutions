import sys
COW = set()
for s in ["Cow is a domesticated animal.", "She helps mankind in many ways.", "Her milk is very healthy for babies.", "Cows usually eat green grass but they can survive on other things too.", "Blah blah blah."]:
    COW.add(' '.join(s.split()))
lines = sys.stdin.read().splitlines()
idx = 0
def next_nonempty():
    global idx
    while idx < len(lines) and lines[idx].strip() == '':
        idx += 1
    if idx >= len(lines):
        return None
    v = lines[idx].strip()
    idx += 1
    return v
out = []
t_line = next_nonempty()
if t_line is None:
    sys.exit()
T = int(t_line)
for _ in range(T):
    topic = next_nonempty()
    n = int(next_nonempty())
    found = False
    for _ in range(n):
        line = lines[idx].strip() if idx < len(lines) else ''
        idx += 1
        norm = ' '.join(line.split())
        if norm in COW:
            found = True
    if topic.lower() == 'cow':
        out.append("Not cheating")
    else:
        out.append("Cheating" if found else "Not cheating")
sys.stdout.write("\n".join(out) + "\n")
