#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int LOGN = 18;
static const int BITS = 30;
static const int MAXNODE = 2 * MAXN * 31 + 10;

int n, qn;
int val_[MAXN];

int head[MAXN], nxtE[2 * MAXN], toE[2 * MAXN], ecnt = 0;
int par_[MAXN], dep_[MAXN], tin_[MAXN], sz_[MAXN], order_[MAXN], timer_ = 0;
int up_[LOGN][MAXN];

int ch0[MAXNODE], ch1[MAXNODE], cnt_[MAXNODE], tot = 0;
int rtPath[MAXN], rtOrder[MAXN];

/* ---------- fast input ---------- */
namespace fastio {
static const int BUFSZ = 1 << 20;
char buf[BUFSZ];
int blen = 0, bpos = 0;

inline int gc() {
    if (bpos >= blen) {
        blen = (int)fread(buf, 1, BUFSZ, stdin);
        bpos = 0;
        if (blen <= 0) return -1;
    }
    return buf[bpos++];
}

inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}
}  // namespace fastio

/* ---------- persistent binary trie ---------- */
inline int insertNode(int prev, int v) {
    int root = ++tot;
    ch0[root] = ch0[prev];
    ch1[root] = ch1[prev];
    cnt_[root] = cnt_[prev] + 1;
    int cur = root, p = prev;
    for (int b = BITS - 1; b >= 0; --b) {
        int d = (v >> b) & 1;
        int pc = d ? ch1[p] : ch0[p];
        int np = ++tot;
        ch0[np] = ch0[pc];
        ch1[np] = ch1[pc];
        cnt_[np] = cnt_[pc] + 1;
        if (d) ch1[cur] = np; else ch0[cur] = np;
        cur = np;
        p = pc;
    }
    return root;
}

/* maximum of (value xor z) over the multiset given by prefix
   versions rtOrder[b] minus rtOrder[a-1] */
int queryRange(int a, int b, int z) {
    int r1 = rtOrder[b], r2 = rtOrder[a - 1];
    int res = 0;
    for (int bit = BITS - 1; bit >= 0; --bit) {
        int d = (((z >> bit) & 1) ^ 1);
        int c1 = d ? ch1[r1] : ch0[r1];
        int c2 = d ? ch1[r2] : ch0[r2];
        if (cnt_[c1] - cnt_[c2] > 0) {
            res |= (1 << bit);
            r1 = c1;
            r2 = c2;
        } else {
            r1 = d ? ch0[r1] : ch1[r1];
            r2 = d ? ch0[r2] : ch1[r2];
        }
    }
    return res;
}

/* ---------- lca ---------- */
int lca(int u, int v) {
    if (dep_[u] < dep_[v]) swap(u, v);
    int diff = dep_[u] - dep_[v];
    for (int b = 0; b < LOGN; ++b)
        if ((diff >> b) & 1) u = up_[b][u];
    if (u == v) return u;
    for (int b = LOGN - 1; b >= 0; --b) {
        if (up_[b][u] != up_[b][v]) {
            u = up_[b][u];
            v = up_[b][v];
        }
    }
    return up_[0][u];
}

/* maximum of (value xor z) over the nodes on the path x..y */
int queryPath(int x, int y, int z) {
    int l = lca(x, y);
    int A = rtPath[x], B = rtPath[y], C = rtPath[l], D = rtPath[par_[l]];
    int res = 0;
    for (int bit = BITS - 1; bit >= 0; --bit) {
        int d = (((z >> bit) & 1) ^ 1);
        int ca = d ? ch1[A] : ch0[A];
        int cb = d ? ch1[B] : ch0[B];
        int cc = d ? ch1[C] : ch0[C];
        int cd = d ? ch1[D] : ch0[D];
        if (cnt_[ca] + cnt_[cb] - cnt_[cc] - cnt_[cd] > 0) {
            res |= (1 << bit);
            A = ca; B = cb; C = cc; D = cd;
        } else {
            A = d ? ch0[A] : ch1[A];
            B = d ? ch0[B] : ch1[B];
            C = d ? ch0[C] : ch1[C];
            D = d ? ch0[D] : ch1[D];
        }
    }
    return res;
}

int main() {
    n = fastio::readInt();
    qn = fastio::readInt();
    for (int i = 1; i <= n; ++i) val_[i] = fastio::readInt();

    for (int i = 1; i <= n; ++i) head[i] = -1;
    for (int i = 1; i <= n - 1; ++i) {
        int u = fastio::readInt(), v = fastio::readInt();
        toE[ecnt] = v; nxtE[ecnt] = head[u]; head[u] = ecnt++;
        toE[ecnt] = u; nxtE[ecnt] = head[v]; head[v] = ecnt++;
    }

    /* iterative dfs: preorder numbering, parent and depth */
    {
        int stk[MAXN], sp = 0;
        stk[sp++] = 1;
        par_[1] = 0;
        dep_[1] = 0;
        while (sp > 0) {
            int u = stk[--sp];
            tin_[u] = ++timer_;
            order_[timer_] = u;
            for (int e = head[u]; e != -1; e = nxtE[e]) {
                int v = toE[e];
                if (v == par_[u]) continue;
                par_[v] = u;
                dep_[v] = dep_[u] + 1;
                stk[sp++] = v;
            }
        }
    }

    /* subtree sizes from the reversed preorder */
    for (int i = 1; i <= n; ++i) sz_[i] = 1;
    for (int i = timer_; i >= 2; --i) sz_[par_[order_[i]]] += sz_[order_[i]];

    /* binary lifting table */
    for (int i = 1; i <= n; ++i) up_[0][i] = par_[i];
    for (int b = 1; b < LOGN; ++b)
        for (int i = 1; i <= n; ++i)
            up_[b][i] = up_[b - 1][up_[b - 1][i]];

    /* build the two persistent tries */
    rtOrder[0] = 0;
    for (int i = 1; i <= n; ++i) {
        int u = order_[i];
        rtOrder[i] = insertNode(rtOrder[i - 1], val_[u]);
        rtPath[u] = insertNode(rtPath[par_[u]], val_[u]);
    }

    /* answer queries */
    static char outbuf[1 << 24];
    int olen = 0;
    for (int i = 1; i <= qn; ++i) {
        int op = fastio::readInt();
        int ans;
        if (op == 1) {
            int x = fastio::readInt(), z = fastio::readInt();
            ans = queryRange(tin_[x], tin_[x] + sz_[x] - 1, z);
        } else {
            int x = fastio::readInt(), y = fastio::readInt(), z = fastio::readInt();
            ans = queryPath(x, y, z);
        }
        char tmp[16];
        int t = 0;
        if (ans == 0) {
            tmp[t++] = '0';
        } else {
            while (ans > 0) { tmp[t++] = (char)('0' + ans % 10); ans /= 10; }
        }
        while (t > 0) outbuf[olen++] = tmp[--t];
        outbuf[olen++] = '\n';
    }
    fwrite(outbuf, 1, (size_t)olen, stdout);
    return 0;
}
