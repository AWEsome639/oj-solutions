import sys
lines = sys.stdin.read().splitlines()
out = []
for line in lines:
    s = line.rstrip('\r')
    cnt = [0]*26
    has = False
    for ch in s:
        if 'a' <= ch <= 'z':
            cnt[ord(ch)-97] += 1; has = True
        elif 'A' <= ch <= 'Z':
            cnt[ord(ch)-65] += 1; has = True
    if not has:
        continue
    best = 0
    for i in range(1, 26):
        if cnt[i] > cnt[best]:
            best = i
    out.append("%s %d" % (chr(65+best), cnt[best]))
sys.stdout.write("\n".join(out) + "\n")
