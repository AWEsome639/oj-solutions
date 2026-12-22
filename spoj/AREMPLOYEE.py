import sys
lines = [l.rstrip('\r').strip() for l in sys.stdin.read().splitlines()]
lines = [l for l in lines if l != '']
sys.stdout.write(" : ".join(lines[:4]) + "\n")
