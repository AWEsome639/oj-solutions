import sys
sys.setrecursionlimit(1000000)
class Node:
    __slots__ = ('k', 'h', 'l', 'r')
    def __init__(self, k):
        self.k = k; self.h = 1; self.l = None; self.r = None
def h(n):
    return n.h if n else 0
def upd(n):
    hl = n.l.h if n.l else 0
    hr = n.r.h if n.r else 0
    n.h = 1 + (hl if hl > hr else hr)
def rotR(y):
    x = y.l
    y.l = x.r
    x.r = y
    upd(y); upd(x)
    return x
def rotL(x):
    y = x.r
    x.r = y.l
    y.l = x
    upd(x); upd(y)
    return y
def insert(n, k):
    if n is None:
        return Node(k)
    if k < n.k:
        n.l = insert(n.l, k)
    elif k > n.k:
        n.r = insert(n.r, k)
    else:
        return n
    upd(n)
    bf = h(n.l) - h(n.r)
    if bf > 1:
        if h(n.l.l) < h(n.l.r):
            n.l = rotL(n.l)
        return rotR(n)
    if bf < -1:
        if h(n.r.r) < h(n.r.l):
            n.r = rotR(n.r)
        return rotL(n)
    return n
def inorder(n, out):
    if n:
        inorder(n.l, out); out.append(n.k); inorder(n.r, out)
def preorder(n, out):
    if n:
        out.append(n.k); preorder(n.l, out); preorder(n.r, out)
def postorder(n, out):
    if n:
        postorder(n.l, out); postorder(n.r, out); out.append(n.k)
d = sys.stdin.buffer.read().split()
if not d:
    sys.exit()
s = d[0].decode()
root = None
for ch in s:
    root = insert(root, ch)
a = []
inorder(root, a); print("".join(a))
b = []
preorder(root, b); print("".join(b))
c = []
postorder(root, c); print("".join(c))
