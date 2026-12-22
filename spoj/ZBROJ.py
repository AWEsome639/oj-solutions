import sys
d = sys.stdin.buffer.read().split()
if len(d) < 2:
    sys.exit()
a = d[0].decode(); b = d[1].decode()
def tomin(s): return s.replace('6','5')
def tomax(s): return s.replace('5','6')
mn = int(tomin(a)) + int(tomin(b))
mx = int(tomax(a)) + int(tomax(b))
print(mn, mx)
