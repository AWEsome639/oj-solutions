import sys
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
n = int(d[0])
words = [w.decode() for w in d[1:1+n]]
ignore = {"a", "in", "is", "on", "of", "and", "the", "for"}
out = ''.join(w[0].upper() for w in words if w.lower() not in ignore)
sys.stdout.write(out + "\n")
