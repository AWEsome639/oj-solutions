import sys
lines = [l.rstrip('\r') for l in sys.stdin.read().splitlines()]
lines = [l.strip() for l in lines if l.strip() != '']
n = int(lines[0]); idx = 1; out = []
for _ in range(n):
    eid = lines[idx]; name = lines[idx+1]; gender = lines[idx+2]; sal = lines[idx+3]; idx += 4
    out.append(eid + " : " + name + " : " + gender + " : " + sal)
sys.stdout.write('\n'.join(out) + '\n')
