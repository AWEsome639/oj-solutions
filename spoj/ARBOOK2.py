import sys
lines = [l.rstrip('\r') for l in sys.stdin.read().splitlines()]
lines = [l.strip() for l in lines if l.strip() != '']
n = int(lines[0]); idx = 1; out = []
for _ in range(n):
    out.append(lines[idx] + " : " + lines[idx+1] + " : " + lines[idx+2] + " : " + lines[idx+3])
    idx += 4
sys.stdout.write('\n'.join(out) + '\n')
