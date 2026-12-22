import sys, re
lines = [l.rstrip('\r') for l in sys.stdin.read().splitlines()]
lines = [l for l in lines if l.strip() != '']
t = int(lines[0].strip())
pat = re.compile(r'TYPE 1:\s*(.*?)\s*,\s*TYPE 2:\s*(.*?)\s*,\s*TYPE 3:\s*(.*?)\s*,\s*TYPE details:\s*(.*)$')
out = []
for i in range(1, t+1):
    line = lines[i]
    m = pat.search(line)
    a = m.group(1).strip(); b = m.group(2).strip(); c = m.group(3).strip(); d = m.group(4).strip()
    if b == '': b = 'NULL'
    if c == '': c = 'NULL'
    out.append("(" + a + "," + b + "," + c + ",'" + d + "')")
sys.stdout.write("\n".join(out) + "\n")
