#include <bits/stdc++.h>
using namespace std;

/* LCT: path xor query, link, cut, point modify */

namespace IO {
const int BUF_SIZE = 1 << 20;
char buf[BUF_SIZE];
int bufLen = 0, bufPos = 0;

inline char getChar() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, BUF_SIZE, stdin);
        bufPos = 0;
        if (bufLen <= 0) return 0;
    }
    return buf[bufPos++];
}

inline bool readInt(int &out) {
    char c = getChar();
    while (c && (c < '0' || c > '9') && c != '-') c = getChar();
    if (!c) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = getChar();
    }
    int v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = getChar();
    }
    out = neg ? -v : v;
    return true;
}
}  // namespace IO

const int MAXN = 100005;

int n, m;
int ch[MAXN][2];   /* splay children */
int fa[MAXN];      /* splay parent, or path parent when this node is a splay root */
int val[MAXN];     /* value of the node */
int xr[MAXN];      /* xor over the splay subtree, i.e. over this aux path segment */
bool rev[MAXN];    /* reverse tag */
int stk[MAXN];     /* stack for pushing tags down before splay */

inline bool isRoot(int x) {
    int f = fa[x];
    return f == 0 || (ch[f][0] != x && ch[f][1] != x);
}

inline void pushUp(int x) {
    xr[x] = xr[ch[x][0]] ^ xr[ch[x][1]] ^ val[x];
}

inline void applyRev(int x) {
    if (!x) return;
    int t = ch[x][0];
    ch[x][0] = ch[x][1];
    ch[x][1] = t;
    rev[x] = !rev[x];
}

inline void pushDown(int x) {
    if (rev[x]) {
        applyRev(ch[x][0]);
        applyRev(ch[x][1]);
        rev[x] = false;
    }
}

inline void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x) ? 1 : 0;
    if (!isRoot(y)) ch[z][ch[z][1] == y ? 1 : 0] = x;
    fa[x] = z;
    ch[y][k] = ch[x][k ^ 1];
    if (ch[x][k ^ 1]) fa[ch[x][k ^ 1]] = y;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    pushUp(y);
    pushUp(x);
}

void splay(int x) {
    int top = 0;
    stk[++top] = x;
    for (int y = x; !isRoot(y);) {
        y = fa[y];
        stk[++top] = y;
    }
    while (top) pushDown(stk[top--]);
    while (!isRoot(x)) {
        int y = fa[x], z = fa[y];
        if (!isRoot(y)) {
            if ((ch[y][0] == x) == (ch[z][0] == y)) rotate(y);
            else rotate(x);
        }
        rotate(x);
    }
}

void access(int x) {
    int last = 0;
    for (int y = x; y; y = fa[y]) {
        splay(y);
        ch[y][1] = last;
        pushUp(y);
        last = y;
    }
    splay(x);
}

void makeRoot(int x) {
    access(x);
    applyRev(x);
}

int findRoot(int x) {
    access(x);
    while (ch[x][0]) {
        pushDown(x);
        x = ch[x][0];
    }
    splay(x);
    return x;
}

void split(int x, int y) {
    makeRoot(x);
    access(y);
}

void link(int x, int y) {
    makeRoot(x);
    if (findRoot(y) == x) return;  /* already connected */
    fa[x] = y;
}

void cut(int x, int y) {
    makeRoot(x);
    if (findRoot(y) != x) return;          /* not connected */
    if (fa[y] != x || ch[y][0] != 0) return;  /* edge (x,y) does not exist */
    ch[x][1] = 0;
    fa[y] = 0;
    pushUp(x);
}

inline void modify(int x, int v) {
    access(x);
    val[x] = v;
    pushUp(x);
}

inline int query(int x, int y) {
    split(x, y);
    return xr[y];
}

int main() {
    if (!IO::readInt(n)) return 0;
    IO::readInt(m);
    for (int i = 1; i <= n; ++i) {
        IO::readInt(val[i]);
        xr[i] = val[i];
    }
    string out;
    out.reserve((size_t)m * 4);
    for (int i = 0; i < m; ++i) {
        int op, x, y;
        IO::readInt(op);
        IO::readInt(x);
        IO::readInt(y);
        if (op == 0) {
            out += to_string(query(x, y));
            out += '\n';
        } else if (op == 1) {
            link(x, y);
        } else if (op == 2) {
            cut(x, y);
        } else {
            modify(x, y);
        }
    }
    if (!out.empty()) fwrite(out.c_str(), 1, out.size(), stdout);
    return 0;
}
