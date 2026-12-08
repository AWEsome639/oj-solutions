// UOJ #58 【WC2013】糖果公园
// 标准 IO（附件仅含 ex_park1.in/ans，无 .h / grader.cpp）=> 必须自带 main
// 做法：树上带修莫队（欧拉序 + 树上莫队 + 时间维），块长 n^(2/3)
#include <cstdio>
#include <cmath>
#include <vector>
#include <algorithm>

// ---------------- 输入输出 ----------------
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9')) c = gc();
    if (c == -1) return 0;
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static char obuf[1 << 22];
static int opos = 0;

static inline void writeLL(long long x) {
    if (x == 0) { obuf[opos++] = '0'; obuf[opos++] = '\n'; return; }
    char tmp[24];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) obuf[opos++] = tmp[--t];
    obuf[opos++] = '\n';
}

// ---------------- 数据 ----------------
static const int MAXN = 100005;
static const int LOG = 18;          // 2^17 = 131072 > 1e5

int n, m, q;
int val[MAXN];                      // 糖果美味指数 v[1..m]
int nw[MAXN];                       // 新奇指数 w[1..n]（非递增）
int col[MAXN];                      // 当前每个点的糖果种类

std::vector<int> adj[MAXN];

int tin[MAXN], tout[MAXN];
int euler[2 * MAXN];
int timer_ = 0;
int dep[MAXN];
int up[LOG][MAXN];
char vis[MAXN];

// 迭代 DFS：求欧拉序 + dep + 倍增表（避免 1e5 链爆栈）
static void buildTree(int root) {
    int st[MAXN], ptr[MAXN];
    int top = 0;
    st[0] = root; ptr[0] = 0; vis[root] = 1;
    up[0][root] = root; dep[root] = 0;
    tin[root] = timer_; euler[timer_++] = root;
    while (top >= 0) {
        int u = st[top];
        if (ptr[top] < (int)adj[u].size()) {
            int nx = adj[u][ptr[top]++];
            if (vis[nx]) continue;
            vis[nx] = 1;
            up[0][nx] = u;
            dep[nx] = dep[u] + 1;
            for (int k = 1; k < LOG; ++k) up[k][nx] = up[k - 1][up[k - 1][nx]];
            tin[nx] = timer_; euler[timer_++] = nx;
            ++top; st[top] = nx; ptr[top] = 0;
        } else {
            tout[u] = timer_; euler[timer_++] = u;
            --top;
        }
    }
}

static inline int lca(int u, int v) {
    if (dep[u] < dep[v]) { int t = u; u = v; v = t; }
    int d = dep[u] - dep[v];
    for (int k = 0; k < LOG; ++k)
        if ((d >> k) & 1) u = up[k][u];
    if (u == v) return u;
    for (int k = LOG - 1; k >= 0; --k)
        if (up[k][u] != up[k][v]) { u = up[k][u]; v = up[k][v]; }
    return up[0][u];
}

// ---------------- 莫队 ----------------
struct Query {
    int l, r, t, extra, id, bl, br;
};
struct Modify {
    int p, c;                       // 用手法：apply 时与 col[p] 交换
};

static Query qs[MAXN];
static Modify ms[MAXN];
static int nq = 0, nm = 0;
static long long ansArr[MAXN];

static int Bsz = 1;

static inline bool cmpQ(const Query &a, const Query &b) {
    if (a.bl != b.bl) return a.bl < b.bl;
    if (a.br != b.br) return (a.bl & 1) ? (a.br > b.br) : (a.br < b.br);
    return (a.br & 1) ? (a.t > b.t) : (a.t < b.t);
}

static int cnt[MAXN];
static char active[MAXN];
static long long curAns = 0;

static inline void toggle(int x) {
    int c = col[x];
    if (active[x]) {
        curAns -= (long long)val[c] * nw[cnt[c]];
        --cnt[c];
        active[x] = 0;
    } else {
        ++cnt[c];
        curAns += (long long)val[c] * nw[cnt[c]];
        active[x] = 1;
    }
}

static inline void applyMod(int i) {
    int p = ms[i].p;
    if (active[p]) {
        int c = col[p];
        curAns -= (long long)val[c] * nw[cnt[c]];
        --cnt[c];
    }
    int tmp = col[p]; col[p] = ms[i].c; ms[i].c = tmp;
    if (active[p]) {
        int c = col[p];
        ++cnt[c];
        curAns += (long long)val[c] * nw[cnt[c]];
    }
}

int main() {
    n = readInt(); m = readInt(); q = readInt();
    if (n <= 0) return 0;
    for (int i = 1; i <= m; ++i) val[i] = readInt();
    for (int i = 1; i <= n; ++i) nw[i] = readInt();
    for (int i = 1; i < n; ++i) {
        int a = readInt(), b = readInt();
        adj[a].push_back(b);
        adj[b].push_back(a);
    }
    for (int i = 1; i <= n; ++i) col[i] = readInt();
    buildTree(1);
    nw[0] = 0;

    for (int i = 0; i < q; ++i) {
        int t = readInt(), x = readInt(), y = readInt();
        if (t == 0) {
            ms[nm].p = x; ms[nm].c = y; ++nm;
        } else {
            int u = x, v = y;
            if (tin[u] > tin[v]) { int tmp = u; u = v; v = tmp; }
            Query cur;
            int p = lca(u, v);
            if (p == u) { cur.l = tin[u]; cur.r = tin[v]; cur.extra = -1; }
            else        { cur.l = tout[u]; cur.r = tin[v]; cur.extra = p; }
            cur.t = nm; cur.id = nq;
            qs[nq++] = cur;
        }
    }

    if (nq == 0) {
        if (opos) fwrite(obuf, 1, opos, stdout);
        return 0;
    }

    int N2 = 2 * n;
    if (nm == 0) {
        Bsz = (int)std::sqrt((double)N2);
    } else {
        Bsz = (int)std::pow((double)N2, 2.0 / 3.0);
    }
    if (Bsz < 1) Bsz = 1;
    for (int i = 0; i < nq; ++i) {
        qs[i].bl = qs[i].l / Bsz;
        qs[i].br = qs[i].r / Bsz;
    }
    std::sort(qs, qs + nq, cmpQ);

    int L = 0, R = -1, T = 0;
    for (int i = 0; i < nq; ++i) {
        const Query &cq = qs[i];
        while (T < cq.t) applyMod(T++);
        while (T > cq.t) applyMod(--T);
        while (L > cq.l) toggle(euler[--L]);
        while (R < cq.r) toggle(euler[++R]);
        while (L < cq.l) toggle(euler[L++]);
        while (R > cq.r) toggle(euler[R--]);
        if (cq.extra != -1) {
            toggle(cq.extra);
            ansArr[cq.id] = curAns;
            toggle(cq.extra);
        } else {
            ansArr[cq.id] = curAns;
        }
    }

    for (int i = 0; i < nq; ++i) {
        writeLL(ansArr[i]);
        if (opos > (1 << 22) - 32) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    }
    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
