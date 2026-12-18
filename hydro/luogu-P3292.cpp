#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 20005;
static const int LOG = 16;
static const int MAXB = 60;

int n, q;
unsigned long long val[MAXN];
int head[MAXN], to[MAXN << 1], nxt[MAXN << 1], ecnt;
int dep[MAXN];
int up[LOG][MAXN];
int que[MAXN];

unsigned long long bas[MAXN][MAXB + 1];
int bpos[MAXN][MAXB + 1];

static inline void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

static inline void insertPathBasis(int node, unsigned long long x, int pos) {
    unsigned long long *b = bas[node];
    int *p = bpos[node];
    for (int i = MAXB; i >= 0; --i) {
        if (((x >> i) & 1ULL) == 0) continue;
        if (b[i] == 0) {
            b[i] = x;
            p[i] = pos;
            return;
        }
        if (p[i] < pos) {
            unsigned long long tb = b[i];
            b[i] = x;
            x = tb;
            int tp = p[i];
            p[i] = pos;
            pos = tp;
        }
        x ^= b[i];
    }
}

static inline int getLCA(int u, int v) {
    if (dep[u] < dep[v]) swap(u, v);
    int d = dep[u] - dep[v];
    for (int k = 0; k < LOG; ++k) {
        if ((d >> k) & 1) u = up[k][u];
    }
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k) {
        if (up[k][u] != up[k][v]) {
            u = up[k][u];
            v = up[k][v];
        }
    }
    return up[0][u];
}

class FastInput {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int idx, size;
    char getChar() {
        if (idx >= size) {
            size = (int)fread(buf, 1, SZ, stdin);
            idx = 0;
            if (size == 0) return 0;
        }
        return buf[idx++];
    }
public:
    FastInput() : idx(0), size(0) {}
    bool readInt(int &out) {
        char c = getChar();
        while (c && (c < '0' || c > '9')) c = getChar();
        if (!c) return false;
        int x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = getChar();
        }
        out = x;
        return true;
    }
    bool readULL(unsigned long long &out) {
        char c = getChar();
        while (c && (c < '0' || c > '9')) c = getChar();
        if (!c) return false;
        unsigned long long x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (unsigned long long)(c - '0');
            c = getChar();
        }
        out = x;
        return true;
    }
};

class FastOutput {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int idx;
public:
    FastOutput() : idx(0) {}
    ~FastOutput() { flush(); }
    void flush() {
        if (idx) {
            fwrite(buf, 1, idx, stdout);
            idx = 0;
        }
    }
    void writeULL(unsigned long long x) {
        char s[24];
        int n = 0;
        if (x == 0) s[n++] = '0';
        else {
            while (x) {
                s[n++] = (char)('0' + (x % 10));
                x /= 10;
            }
        }
        while (n) {
            if (idx == SZ) flush();
            buf[idx++] = s[--n];
        }
        if (idx == SZ) flush();
        buf[idx++] = '\n';
    }
};

int main() {
    FastInput in;
    if (!in.readInt(n)) return 0;
    in.readInt(q);
    for (int i = 1; i <= n; ++i) in.readULL(val[i]);
    for (int i = 1; i < n; ++i) {
        int x = 0, y = 0;
        in.readInt(x);
        in.readInt(y);
        addEdge(x, y);
        addEdge(y, x);
    }

    // Root the tree at node 1 and build a linear basis for every root path.
    for (int k = 0; k < LOG; ++k) up[k][1] = 1;
    dep[1] = 0;
    insertPathBasis(1, val[1], 1);

    int qh = 0, qt = 0;
    que[qt++] = 1;
    while (qh < qt) {
        int u = que[qh++];
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == up[0][u]) continue;
            up[0][v] = u;
            dep[v] = dep[u] + 1;
            for (int k = 1; k < LOG; ++k) {
                up[k][v] = up[k - 1][up[k - 1][v]];
            }
            for (int i = 0; i <= MAXB; ++i) {
                bas[v][i] = bas[u][i];
                bpos[v][i] = bpos[u][i];
            }
            insertPathBasis(v, val[v], dep[v] + 1);
            que[qt++] = v;
        }
    }

    FastOutput out;
    for (int qi = 0; qi < q; ++qi) {
        int u = 0, v = 0;
        in.readInt(u);
        in.readInt(v);
        int w = getLCA(u, v);
        int threshold = dep[w] + 1;

        int cu = 0, cv = 0;
        for (int i = 0; i <= MAXB; ++i) {
            if (bpos[u][i] >= threshold) ++cu;
            if (bpos[v][i] >= threshold) ++cv;
        }
        if (cu < cv) swap(u, v);

        unsigned long long temp[MAXB + 1];
        for (int i = 0; i <= MAXB; ++i) temp[i] = 0;

        for (int i = 0; i <= MAXB; ++i) {
            if (bpos[u][i] >= threshold) temp[i] = bas[u][i];
        }

        for (int i = MAXB; i >= 0; --i) {
            if (bpos[v][i] < threshold) continue;
            unsigned long long x = bas[v][i];
            for (int j = i; x && j >= 0; --j) {
                if ((x >> j) & 1ULL) {
                    if (temp[j]) {
                        x ^= temp[j];
                    } else {
                        temp[j] = x;
                        break;
                    }
                }
            }
        }

        unsigned long long ans = 0;
        for (int i = MAXB; i >= 0; --i) {
            if (temp[i]) {
                unsigned long long cand = ans ^ temp[i];
                if (cand > ans) ans = cand;
            }
        }
        out.writeULL(ans);
    }
    out.flush();
    return 0;
}
