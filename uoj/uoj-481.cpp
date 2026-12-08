#include <bits/stdc++.h>
using namespace std;

static inline int rdInt() {
    static char buf[1 << 25];
    static size_t len = 0, pos = 0;
    static bool init = false;
    if (!init) { len = fread(buf, 1, sizeof(buf), stdin); init = true; }
    while (pos < len && (buf[pos] < '0' || buf[pos] > '9') && buf[pos] != '-') ++pos;
    bool neg = false;
    if (pos < len && buf[pos] == '-') { neg = true; ++pos; }
    long long x = 0;
    while (pos < len && buf[pos] >= '0' && buf[pos] <= '9') { x = x * 10 + (buf[pos] - '0'); ++pos; }
    return (int)(neg ? -x : x);
}

static const int MAXN = 70005;
static const int MAXM = 150005;

int n, m, W, H;
int px[MAXN], py[MAXN];
long long dval[MAXN];

/* devices, CSR by city */
int head[MAXN], nxt[MAXM];
int dvT[MAXM], dvL[MAXM], dvR[MAXM], dvD[MAXM], dvU[MAXM];

/* segment tree over x: each node keeps its points sorted by y, plus DSU "next alive" */
static vector<int> seg[4 * MAXN];
static vector<int> par[4 * MAXN];
static int aliveCnt[4 * MAXN];

static int findp(int node, int j) {
    vector<int> &v = par[node];
    int r = j;
    while (v[r] != r) r = v[r];
    while (v[j] != r) { int t = v[j]; v[j] = r; j = t; }
    return r;
}

static void build(int node, int l, int r) {
    vector<int> &v = seg[node];
    sort(v.begin(), v.end(), [](int a, int b) { return py[a] < py[b]; });
    par[node].assign(v.size() + 1, 0);
    for (size_t i = 0; i <= v.size(); ++i) par[node][i] = (int)i;
    aliveCnt[node] = (int)v.size();
    if (l == r) return;
    int mid = (l + r) >> 1;
    build(node << 1, l, mid);
    build(node << 1 | 1, mid + 1, r);
}

static void insert(int node, int l, int r, int x, int id) {
    seg[node].push_back(id);
    if (l == r) return;
    int mid = (l + r) >> 1;
    if (x <= mid) insert(node << 1, l, mid, x, id);
    else insert(node << 1 | 1, mid + 1, r, x, id);
}

typedef pair<long long, int> PLI;
static priority_queue<PLI, vector<PLI>, greater<PLI> > pq;

static void settle(int city, long long key);

static void rangeGet(int node, int l, int r, int ql, int qr, int D, int U, long long key) {
    if (r < ql || l > qr || aliveCnt[node] == 0) return;
    if (ql <= l && r <= qr) {
        vector<int> &v = seg[node];
        int len = (int)v.size();
        int p = (int)(lower_bound(v.begin(), v.end(), D,
                 [](int id, int val) { return py[id] < val; }) - v.begin());
        p = findp(node, p);
        while (p < len) {
            int q = v[p];
            if (py[q] > U) break;
            if (dval[q] < 0) {
                dval[q] = key;
                settle(q, key);
            }
            par[node][p] = findp(node, p + 1);
            --aliveCnt[node];
            p = findp(node, p);
        }
        return;
    }
    int mid = (l + r) >> 1;
    rangeGet(node << 1, l, mid, ql, qr, D, U, key);
    rangeGet(node << 1 | 1, mid + 1, r, ql, qr, D, U, key);
}

static void settle(int city, long long key) {
    for (int e = head[city]; e; e = nxt[e]) {
        pq.push(PLI(key + dvT[e], e));
    }
}

int main() {
    n = rdInt(); m = rdInt(); W = rdInt(); H = rdInt();
    (void)H;
    for (int i = 1; i <= n; ++i) { px[i] = rdInt(); py[i] = rdInt(); }
    for (int e = 1; e <= m; ++e) {
        int p = rdInt();
        dvT[e] = rdInt(); dvL[e] = rdInt(); dvR[e] = rdInt(); dvD[e] = rdInt(); dvU[e] = rdInt();
        nxt[e] = head[p]; head[p] = e;
    }
    for (int i = 1; i <= n; ++i) dval[i] = -1;
    for (int i = 1; i <= n; ++i) insert(1, 1, W, px[i], i);
    build(1, 1, W);

    dval[1] = 0;
    settle(1, 0);
    while (!pq.empty()) {
        PLI top = pq.top(); pq.pop();
        long long key = top.first;
        int e = top.second;
        rangeGet(1, 1, W, dvL[e], dvR[e], dvD[e], dvU[e], key);
    }
    /* output */
    {
        static char obuf[1 << 22];
        size_t olen = 0;
        auto put = [&](long long x) {
            char tmp[24]; int tl = 0;
            if (x < 0) { obuf[olen++] = '-'; obuf[olen++] = '1'; obuf[olen++] = '\n'; return; }
            if (x == 0) tmp[tl++] = '0';
            while (x > 0) { tmp[tl++] = char('0' + x % 10); x /= 10; }
            while (tl) { obuf[olen++] = tmp[--tl]; if (olen + 32 >= sizeof(obuf)) { fwrite(obuf, 1, olen, stdout); olen = 0; } }
            obuf[olen++] = '\n';
        };
        for (int i = 2; i <= n; ++i) put(dval[i]);
        if (olen) fwrite(obuf, 1, olen, stdout);
    }
    return 0;
}
