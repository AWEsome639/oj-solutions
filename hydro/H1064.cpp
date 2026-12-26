#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 100000 + 5;
static const int MAXLOG = 18;

static int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], ecnt = 0;
static int tin[MAXN], sz[MAXN], dep[MAXN], par[MAXN], seqNode[MAXN], da[MAXN], val[MAXN];
static int up[MAXLOG][MAXN];

struct Ask { int l, r, sign, id; };

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static inline int readInt() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    int c;
    do {
        c = ibuf[ipos++];
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    } while (c <= ' ');
    int x = 0;
    while (c >= '0' && c <= '9') {
        x = x * 10 + (c - '0');
        if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) break; }
        c = ibuf[ipos++];
    }
    return x;
}

static inline int jumpUp(int u, int steps) {
    for (int k = 0; steps; k++, steps >>= 1) if (steps & 1) u = up[k][u];
    return u;
}

int main() {
    int n = readInt(), m = readInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= n; i++) val[i] = readInt();
    for (int i = 1; i <= n; i++) head[i] = -1;
    for (int i = 0; i < n - 1; i++) {
        int u = readInt(), v = readInt();
        to[ecnt] = v; nxt[ecnt] = head[u]; head[u] = ecnt++;
        to[ecnt] = u; nxt[ecnt] = head[v]; head[v] = ecnt++;
    }
    // coordinate compress
    vector<int> b(n);
    for (int i = 1; i <= n; i++) b[i - 1] = val[i];
    sort(b.begin(), b.end());
    b.erase(unique(b.begin(), b.end()), b.end());
    for (int i = 1; i <= n; i++) val[i] = (int)(lower_bound(b.begin(), b.end(), val[i]) - b.begin()) + 1;
    // iterative DFS preorder
    int timer = 0;
    static int st[MAXN], iterE[MAXN];
    int sp = 0;
    par[1] = 0; dep[1] = 0;
    tin[1] = ++timer; seqNode[timer] = 1; da[timer] = val[1];
    iterE[1] = head[1];
    st[sp++] = 1;
    while (sp > 0) {
        int u = st[sp - 1];
        int &e = iterE[u];
        if (e == -1) { sp--; continue; }
        int v = to[e]; e = nxt[e];
        if (v == par[u]) continue;
        par[v] = u; dep[v] = dep[u] + 1;
        tin[v] = ++timer; seqNode[timer] = v; da[timer] = val[v];
        iterE[v] = head[v];
        st[sp++] = v;
    }
    // sizes
    for (int i = 1; i <= n; i++) sz[i] = 1;
    for (int i = n; i >= 2; i--) {
        int u = seqNode[i];
        sz[par[u]] += sz[u];
    }
    // binary lifting
    for (int i = 1; i <= n; i++) up[0][i] = par[i];
    for (int k = 1; k < MAXLOG; k++) {
        for (int i = 1; i <= n; i++) up[k][i] = up[k - 1][up[k - 1][i]];
    }
    vector<Ask> as;
    as.reserve((size_t)m * 2 + 16);
    vector<ll> ans;
    ans.reserve(m);
    int root = 1;
    auto brk = [&](int x, vector<pair<int, int> >& vec) {
        if (x == root) { vec.push_back(make_pair(n, 1)); return; }
        int s = root;
        if (dep[x] < dep[root]) s = jumpUp(s, dep[root] - dep[x] - 1);
        if (dep[x] >= dep[root] || par[s] != x) {
            vec.push_back(make_pair(tin[x] + sz[x] - 1, 1));
            if (tin[x] != 1) vec.push_back(make_pair(tin[x] - 1, -1));
        } else {
            int l = tin[s], r = tin[s] + sz[s] - 1;
            if (r != n) {
                vec.push_back(make_pair(n, 1));
                vec.push_back(make_pair(r, -1));
            }
            if (l != 1) vec.push_back(make_pair(l - 1, 1));
        }
    };
    int qcnt = 0;
    vector<pair<int, int> > ta, tb;
    for (int i = 0; i < m; i++) {
        int opt = readInt();
        if (opt == 1) {
            root = readInt();
        } else {
            int x = readInt(), y = readInt();
            ta.clear(); tb.clear();
            brk(x, ta); brk(y, tb);
            int id = qcnt++;
            ans.push_back(0);
            for (size_t ia = 0; ia < ta.size(); ia++) {
                for (size_t ib = 0; ib < tb.size(); ib++) {
                    int a = ta[ia].first, bb = tb[ib].first;
                    int sign = ta[ia].second * tb[ib].second;
                    if (a > bb) swap(a, bb);
                    as.push_back({a, bb, sign, id});
                }
            }
        }
    }
    if (!as.empty()) {
        vector<int> belong(n + 1);
        int mbs = max(1, (int)(n / sqrt(as.size() * 2.0 / 3.0)));
        for (int i = 1; i <= n; i++) belong[i] = (i - 1) / mbs + 1;
        sort(as.begin(), as.end(), [&](const Ask& A, const Ask& B) {
            if (belong[A.l] != belong[B.l]) return belong[A.l] < belong[B.l];
            if (belong[A.l] & 1) return A.r < B.r;
            return A.r > B.r;
        });
        vector<int> cnt0(n + 1, 0), cnt1(n + 1, 0);
        ll calc = 0;
        int L = 0, R = 0;
        for (size_t idx = 0; idx < as.size(); idx++) {
            int l = as[idx].l, r = as[idx].r;
            while (R < r) { ++R; int v = da[R]; ++cnt1[v]; calc += cnt0[v]; }
            while (L < l) { ++L; int v = da[L]; ++cnt0[v]; calc += cnt1[v]; }
            while (R > r) { int v = da[R]; --cnt1[v]; calc -= cnt0[v]; --R; }
            while (L > l) { int v = da[L]; --cnt0[v]; calc -= cnt1[v]; --L; }
            ans[as[idx].id] += (ll)as[idx].sign * calc;
        }
    }
    string out;
    out.reserve(ans.size() * 8);
    char buf[32];
    for (size_t i = 0; i < ans.size(); i++) {
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans[i]);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
