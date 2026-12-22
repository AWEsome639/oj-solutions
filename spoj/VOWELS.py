import sys
s = ''.join(sys.stdin.read().split())
print(sum(1 for ch in s if ch in 'aeiouyAEIOUY'))
