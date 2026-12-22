import sys
d = sys.stdin.buffer.read().split()
if len(d) < 2:
    sys.exit()
a = d[0].decode(); b = d[1].decode()
ra = a[::-1]; rb = b[::-1]
print(ra if ra > rb else rb)
