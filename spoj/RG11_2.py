import sys
def vow(c):
    return c in 'aeiou'
out = []
for s in sys.stdin.read().split():
    if s == 'end':
        break
    ok = True
    if not any(vow(c) for c in s):
        ok = False
    for i in range(len(s) - 2):
        if vow(s[i]) == vow(s[i+1]) == vow(s[i+2]):
            ok = False
    for i in range(len(s) - 1):
        if s[i] == s[i+1] and s[i] not in 'eo':
            ok = False
    out.append("<%s> is %sacceptable." % (s, "" if ok else "not "))
print("\n".join(out))
