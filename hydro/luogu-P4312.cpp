#include <bits/stdc++.h>

/* Dynamic forest: link, point update, path sum query, connectivity query.
   Solved with a Link-Cut Tree. */

namespace io {
const int BUFSZ = 1 << 20;
char buf[BUFSZ];
int blen = 0, bpos = 0;

inline int gc() {
    if (bpos == blen) {
        blen = (int)fread(buf, 1, BUFSZ, stdin);
        bpos = 0;
        if (blen <= 0) {
            blen = 0;
            return -1;
        }
    }
    return buf[bpos++];
}

inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') {
        neg = true;
        c = gc();
    }
    x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        c = gc();
    }
    if (neg) x = -x;
    return true;
}

inline void readWord(char *s) {
    int c = gc();
    while (c != -1 && c <= ' ') c = gc();
    int t = 0;
    while (c != -1 && c > ' ') {
        s[t++] = (char)c;
        c = gc();
    }
    s[t] = 0;
}
}  // namespace io

static const int MAXN = 30005;

int ch[MAXN][2];
int fa[MAXN];
int val[MAXN];
int sumv[MAXN];
unsigned char revTag[MAXN];

inline bool isRoot(int x) {
    int f = fa[x];
    return ch[f][0] != x && ch[f][1] != x;
}

inline void pushUp(int x) {
    sumv[x] = sumv[ch[x][0]] + sumv[ch[x][1]] + val[x];
}

inline void applyRev(int x) {
    if (!x) return;
    int t = ch[x][0];
    ch[x][0] = ch[x][1];
    ch[x][1] = t;
    revTag[x] ^= 1;
}

inline void pushDown(int x) {
    if (revTag[x]) {
        applyRev(ch[x][0]);
        applyRev(ch[x][1]);
        revTag[x] = 0;
    }
}

/* Push all lazy tags from the top of the auxiliary tree down to x. */
void pushPath(int x) {
    static int stk[MAXN];
    int top = 0;
    int y = x;
    stk[top++] = y;
    while (!isRoot(y)) {
        y = fa[y];
        stk[top++] = y;
    }
    while (top > 0) pushDown(stk[--top]);
}

void rotate(int x) {
    int y = fa[x];
    int z = fa[y];
    int k = (ch[y][1] == x);
    if (!isRoot(y)) ch[z][ch[z][1] == y] = x;
    fa[x] = z;
    ch[y][k] = ch[x][k ^ 1];
    if (ch[x][k ^ 1]) fa[ch[x][k ^ 1]] = y;
    ch[x][k ^ 1] = y;
    fa[y] = x;
    pushUp(y);
    pushUp(x);
}

void splay(int x) {
    pushPath(x);
    while (!isRoot(x)) {
        int y = fa[x];
        int z = fa[y];
        if (!isRoot(y)) {
            bool same = (ch[y][0] == x) == (ch[z][0] == y);
            if (same) rotate(y);
            else rotate(x);
        }
        rotate(x);
    }
}

/* Make the path from the represented-tree root to x the preferred path,
   then splay x to the root of its auxiliary tree. */
void access(int x) {
    int y = 0;
    int z = x;
    while (z) {
        splay(z);
        ch[z][1] = y;
        pushUp(z);
        y = z;
        z = fa[z];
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

void link(int x, int y) {
    makeRoot(x);
    fa[x] = y;
}

/* Expose the u-v path; afterwards sumv[v] is the path sum. */
void split(int x, int y) {
    makeRoot(x);
    access(y);
}

void pointUpdate(int x, int v) {
    access(x);
    val[x] = v;
    pushUp(x);
}

int main() {
    int n = 0;
    if (!io::readInt(n)) return 0;
    for (int i = 1; i <= n; ++i) {
        io::readInt(val[i]);
        sumv[i] = val[i];
    }
    int q = 0;
    io::readInt(q);

    std::string out;
    out.reserve((size_t)q * 8);
    char cmd[16];

    for (int qi = 0; qi < q; ++qi) {
        io::readWord(cmd);
        if (cmd[0] == 'b') {
            int u = 0, v = 0;
            io::readInt(u);
            io::readInt(v);
            if (findRoot(u) == findRoot(v)) {
                out += "no\n";
            } else {
                link(u, v);
                out += "yes\n";
            }
        } else if (cmd[0] == 'p') {
            int u = 0, x = 0;
            io::readInt(u);
            io::readInt(x);
            pointUpdate(u, x);
        } else {
            int u = 0, v = 0;
            io::readInt(u);
            io::readInt(v);
            if (findRoot(u) != findRoot(v)) {
                out += "impossible\n";
            } else {
                split(u, v);
                char tmp[16];
                int len = 0;
                int s = sumv[v];
                if (s == 0) {
                    tmp[len++] = '0';
                } else {
                    while (s > 0) {
                        tmp[len++] = (char)('0' + s % 10);
                        s /= 10;
                    }
                }
                while (len > 0) out += tmp[--len];
                out += '\n';
            }
        }
    }

    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
