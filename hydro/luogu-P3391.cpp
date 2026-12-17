#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;

int ch[MAXN][2];
int fa[MAXN];
int sz[MAXN];
int val[MAXN];
bool rev[MAXN];
int root, tot;

namespace IO {
const int BUF = 1 << 20;
char ibuf[BUF];
int ipos = 0, ilen = 0;
inline char gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, BUF, stdin);
        ipos = 0;
        if (ilen <= 0) return 0;
    }
    return ibuf[ipos++];
}
inline bool readInt(int &x) {
    char c = gc();
    while (c && (c < '0' || c > '9') && c != '-') c = gc();
    if (!c) return false;
    int sgn = 1;
    if (c == '-') {
        sgn = -1;
        c = gc();
    }
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    x *= sgn;
    return true;
}
char obuf[BUF];
int opos = 0;
inline void flush() {
    if (opos > 0) {
        fwrite(obuf, 1, opos, stdout);
        opos = 0;
    }
}
inline void wc(char c) {
    if (opos == BUF) flush();
    obuf[opos++] = c;
}
inline void writeInt(int x) {
    if (x == 0) {
        wc('0');
        return;
    }
    char t[16];
    int k = 0;
    if (x < 0) {
        wc('-');
        x = -x;
    }
    while (x > 0) {
        t[k++] = (char)('0' + x % 10);
        x /= 10;
    }
    while (k > 0) wc(t[--k]);
}
}  // namespace IO

// Build a perfectly balanced tree over positions [l, r].
// Position p holds value p - 1, so position 1 and n+2 are sentinels.
int build(int l, int r, int f) {
    if (l > r) return 0;
    int mid = (l + r) >> 1;
    int x = ++tot;
    val[x] = mid - 1;
    fa[x] = f;
    sz[x] = 1;
    ch[x][0] = build(l, mid - 1, x);
    ch[x][1] = build(mid + 1, r, x);
    sz[x] = sz[ch[x][0]] + sz[ch[x][1]] + 1;
    return x;
}

inline void pushup(int x) {
    sz[x] = sz[ch[x][0]] + sz[ch[x][1]] + 1;
}

// Push the reverse tag down one level.
inline void pushdown(int x) {
    if (!rev[x]) return;
    int a = ch[x][0], b = ch[x][1];
    if (a) rev[a] = !rev[a];
    if (b) rev[b] = !rev[b];
    ch[x][0] = b;
    ch[x][1] = a;
    rev[x] = false;
}

inline void rotate(int x) {
    int y = fa[x], z = fa[y];
    int k = (ch[y][1] == x);
    pushdown(y);
    pushdown(x);
    ch[y][k] = ch[x][k ^ 1];
    if (ch[x][k ^ 1]) fa[ch[x][k ^ 1]] = y;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    fa[x] = z;
    if (z) {
        if (ch[z][0] == y)
            ch[z][0] = x;
        else if (ch[z][1] == y)
            ch[z][1] = x;
    }
    pushup(y);
    pushup(x);
}

void splay(int x, int goal) {
    static int stk[MAXN];
    int top = 0, y = x;
    stk[++top] = y;
    while (fa[y] != goal) {
        y = fa[y];
        stk[++top] = y;
    }
    while (top > 0) pushdown(stk[top--]);
    while (fa[x] != goal) {
        int y2 = fa[x], z = fa[y2];
        if (z != goal) {
            if ((ch[y2][0] == x) == (ch[z][0] == y2))
                rotate(y2);
            else
                rotate(x);
        }
        rotate(x);
    }
    if (goal == 0) root = x;
}

// Return the node standing at in-order rank k (1-based).
int kth(int k) {
    int x = root;
    while (true) {
        pushdown(x);
        int l = sz[ch[x][0]];
        if (k <= l) {
            x = ch[x][0];
        } else if (k == l + 1) {
            return x;
        } else {
            k -= l + 1;
            x = ch[x][1];
        }
    }
}

int main() {
    int n, m;
    if (!IO::readInt(n)) return 0;
    IO::readInt(m);
    root = build(1, n + 2, 0);
    for (int i = 0; i < m; ++i) {
        int l, r;
        IO::readInt(l);
        IO::readInt(r);
        // Isolate values l..r between the two sentinels.
        splay(kth(l), 0);
        splay(kth(r + 2), root);
        int t = ch[ch[root][1]][0];
        if (t) rev[t] = !rev[t];
    }

    // Iterative in-order traversal, skipping the two sentinels.
    static int stk[MAXN];
    int top = 0;
    int cur = root;
    bool first = true;
    while (cur || top > 0) {
        while (cur) {
            pushdown(cur);
            stk[top++] = cur;
            cur = ch[cur][0];
        }
        cur = stk[--top];
        int v = val[cur];
        if (v >= 1 && v <= n) {
            if (!first) IO::wc(' ');
            first = false;
            IO::writeInt(v);
        }
        cur = ch[cur][1];
    }
    IO::wc('\n');
    IO::flush();
    return 0;
}
