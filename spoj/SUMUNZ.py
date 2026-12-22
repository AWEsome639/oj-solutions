import sys
data = sys.stdin.read().strip()
if not data:
    print(0)
else:
    try:
        lst = eval(data)
    except Exception:
        lst = []
    s = 0
    for x in lst:
        if x == 0:
            break
        s += x
    print(s)
