#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 200005;
static const int MAXT = MAXN * 20;

/* persistent segment tree: left child, right child, subtree count */
int lc[MAXT], rc[MAXT], cntv[MAXT];
int tot = 0;
int root[MAXN];
int a[MAXN], b[MAXN];

/* node 0 is the empty (all-zero) tree, so no explicit build is needed */
int update(int prev, int l, int r, int pos) {
    int p = ++tot;
    lc[p] = lc[prev];
    rc[p] = rc[prev];
    cntv[p] = cntv[prev] + 1;
    if (l == r) return p;
    int mid = (l + r) >> 1;
    if (pos <= mid) lc[p] = update(lc[prev], l, mid, pos);
    else rc[p] = update(rc[prev], mid + 1, r, pos);
    return p;
}

/* k-th smallest inside the difference of versions u (older) and v (newer) */
int query(int u, int v, int l, int r, int k) {
    if (l == r) return l;
    int mid = (l + r) >> 1;
    int left = cntv[lc[v]] - cntv[lc[u]];
    if (k <= left) return query(lc[u], lc[v], l, mid, k);
    return query(rc[u], rc[v], mid + 1, r, k - left);
}

/* fast input */
namespace io {
const int BUFS = 1 << 20;
char buf[BUFS];
int len = 0, pos = 0;

inline int gc() {
    if (pos == len) {
        len = (int)fread(buf, 1, BUFS, stdin);
        pos = 0;
        if (len <= 0) return -1;
    }
    return (unsigned char)buf[pos++];
}

inline bool readInt(int &x) {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    if (c == -1) return false;
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    long long v = 0;
    while (c >= '0' && c <= '9') { v = v * 10 + (c - '0'); c = gc(); }
    x = (int)(v * sign);
    return true;
}
}  /* namespace io */

/* fast output */
namespace ow {
char buf[1 << 20];
int pos = 0;

inline void flush() {
    if (pos) { fwrite(buf, 1, pos, stdout); pos = 0; }
}

inline void writeInt(int x) {
    if (x == 0) {
        buf[pos++] = '0';
        buf[pos++] = '\n';
        return;
    }
    if (x < 0) { buf[pos++] = '-'; x = -x; }
    char tmp[16];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) buf[pos++] = tmp[--t];
    buf[pos++] = '\n';
    if (pos > (1 << 20) - 32) flush();
}
}  /* namespace ow */

int main() {
    int n, m;
    if (!io::readInt(n)) return 0;
    io::readInt(m);

    for (int i = 1; i <= n; ++i) {
        io::readInt(a[i]);
        b[i] = a[i];
    }

    /* coordinate compression */
    sort(b + 1, b + n + 1);
    int uniq = (int)(unique(b + 1, b + n + 1) - (b + 1));

    /* versions 1..n; root[0] = 0 is the empty tree */
    root[0] = 0;
    for (int i = 1; i <= n; ++i) {
        int pos = (int)(lower_bound(b + 1, b + uniq + 1, a[i]) - b);
        root[i] = update(root[i - 1], 1, uniq, pos);
    }

    for (int i = 0; i < m; ++i) {
        int l, r, k;
        io::readInt(l);
        io::readInt(r);
        io::readInt(k);
        ow::writeInt(b[query(root[l - 1], root[r], 1, uniq, k)]);
    }

    ow::flush();
    return 0;
}
