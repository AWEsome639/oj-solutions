import sys
from collections import Counter
VAL = {'2':2,'3':3,'4':4,'5':5,'6':6,'7':7,'8':8,'9':9,'T':10,'J':11,'Q':12,'K':13,'A':14}
d = sys.stdin.buffer.read().split()
if not d: sys.exit()
t = int(d[0]); p = 1; out = []
def is_straight(vals):
    if len(set(vals)) != 5: return False
    sv = sorted(vals)
    if sv[4] - sv[0] == 4: return True
    return sv == [2,3,4,5,14]
for _ in range(t):
    cards = [d[p+i].decode() for i in range(5)]; p += 5
    vals = [VAL[c[0]] for c in cards]
    suits = [c[1] for c in cards]
    flush = len(set(suits)) == 1
    straight = is_straight(vals)
    cnt = Counter(vals)
    counts = sorted(cnt.values(), reverse=True)
    sv = sorted(vals)
    if flush and sv == [10,11,12,13,14]:
        name = "royal flush"
    elif flush and straight:
        name = "straight flush"
    elif counts == [4,1]:
        name = "four of a kind"
    elif counts == [3,2]:
        name = "full house"
    elif flush:
        name = "flush"
    elif straight:
        name = "straight"
    elif counts == [3,1,1]:
        name = "three of a kind"
    elif counts == [2,2,1]:
        name = "two pairs"
    elif counts == [2,1,1,1]:
        name = "pair"
    else:
        name = "high card"
    out.append(name)
sys.stdout.write("\n".join(out) + "\n")
