import sys
lines = sys.stdin.read().splitlines()
mp = {' ': '%20', '!': '%21', '$': '%24', '%': '%25', '(': '%28', ')': '%29', '*': '%2a'}
out = []
for line in lines:
    if line.rstrip('\r') == '#':
        break
    s = line.rstrip('\r')
    out.append(''.join(mp.get(c, c) for c in s))
sys.stdout.write('\n'.join(out) + ('\n' if out else ''))
