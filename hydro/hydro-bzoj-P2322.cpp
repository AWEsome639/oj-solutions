#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;

static const int MAXN = 5005;
static const int MAXM = 20005;
static const int TOPBIT = 59;

static int n, m, q;
static int eu[MAXM], ev[MAXM];
static ull ew[MAXM];
static int delq[MAXM];
static bool killed[MAXM];

static int par[MAXN], szn[MAXN];
static ull xr[MAXN];
static ull bas[MAXN][64];
static int rk[MAXN];
static vector<int> mem_[MAXN];
static ull cv[MAXN];

static int root1;
static unordered_set<ull> cosetSet;

static int findRoot(int v, ull &x) {
    if (par[v] == v) { x = 0; return v; }
    ull px;
    int r = findRoot(par[v], px);
    x = xr[v] ^ px;
    par[v] = r;
    xr[v] = x;
    return r;
}

static bool insBasis(int root, ull v, int &newPivot) {
    newPivot = -1;
    for (int i = TOPBIT; i >= 0; --i) {
        if (!((v >> i) & 1ULL)) continue;
        if (bas[root][i]) { v ^= bas[root][i]; continue; }
        for (int j = i - 1; j >= 0; --j) {
            if (((v >> j) & 1ULL) && bas[root][j]) v ^= bas[root][j];
        }
        bas[root][i] = v;
        ++rk[root];
        for (int k = i + 1; k <= TOPBIT; ++k) {
            if (bas[root][k] && (((bas[root][k] >> i) & 1ULL))) bas[root][k] ^= v;
        }
        newPivot = i;
        return true;
    }
    return false;
}

static ull canon(int root, ull v) {
    for (int i = TOPBIT; i >= 0; --i) {
        if (((v >> i) & 1ULL) && bas[root][i]) v ^= bas[root][i];
    }
    return v;
}

static void recomputeAll(int root) {
    cosetSet.clear();
    const vector<int> &mv = mem_[root];
    for (size_t i = 0; i < mv.size(); ++i) {
        ull x;
        findRoot(mv[i], x);
        cv[mv[i]] = canon(root, x);
        cosetSet.insert(cv[mv[i]]);
    }
}

static void applyPivot(int root, int h) {
    const ull b = bas[root][h];
    const vector<int> &mv = mem_[root];
    for (size_t i = 0; i < mv.size(); ++i) {
        if (((cv[mv[i]] >> h) & 1ULL)) cv[mv[i]] ^= b;
    }
    cosetSet.clear();
    for (size_t i = 0; i < mv.size(); ++i) cosetSet.insert(cv[mv[i]]);
}

static void addEdge(int e) {
    ull xa, xb;
    int ra = findRoot(eu[e], xa);
    int rb = findRoot(ev[e], xb);
    if (ra == rb) {
        ull c = xa ^ xb ^ ew[e];
        if (c) {
            int np = -1;
            if (insBasis(ra, c, np) && ra == root1) applyPivot(root1, np);
        }
        return;
    }
    bool involved = (ra == root1 || rb == root1);
    int oldRoot1 = root1;
    if (szn[ra] < szn[rb]) { swap(ra, rb); swap(xa, xb); }
    bool otherIsComp1 = (rb == oldRoot1);
    ull off = xa ^ xb ^ ew[e];
    par[rb] = ra;
    xr[rb] = off;
    szn[ra] += szn[rb];
    int pivots[64], npc = 0;
    for (int i = TOPBIT; i >= 0; --i) {
        if (!bas[rb][i]) continue;
        int np = -1;
        if (insBasis(ra, bas[rb][i], np) && np >= 0) pivots[npc++] = np;
    }
    vector<int> moved;
    moved.swap(mem_[rb]);
    {
        vector<int> &dst = mem_[ra];
        dst.insert(dst.end(), moved.begin(), moved.end());
    }
    if (!involved) return;
    root1 = ra;
    if (otherIsComp1) {
        recomputeAll(ra);
    } else {
        for (int t = 0; t < npc; ++t) applyPivot(ra, pivots[t]);
        for (size_t i = 0; i < moved.size(); ++i) {
            ull x;
            findRoot(moved[i], x);
            cv[moved[i]] = canon(ra, x);
            cosetSet.insert(cv[moved[i]]);
        }
    }
}

static char ibuf[1 << 20];
static size_t ipos = 0, ilen = 0;

static inline int gc() {
    if (ipos >= ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return EOF;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline ull readULL() {
    int c = gc();
    while (c != EOF && c != '-' && (c < '0' || c > '9')) c = gc();
    if (c == EOF) return 0ULL;
    bool neg = false;
    if (c == '-') { neg = true; c = gc(); }
    if (c == EOF) return 0ULL;
    ull v = 0;
    while (c >= '0' && c <= '9') { v = v * 10ULL + (ull)(c - '0'); c = gc(); }
    return neg ? (~v + 1ULL) : v;
}

int main() {
    n = (int)readULL();
    m = (int)readULL();
    q = (int)readULL();
    if (n <= 0) return 0;
    if (q < 0) q = 0;
    for (int i = 1; i <= m; ++i) {
        eu[i] = (int)readULL();
        ev[i] = (int)readULL();
        ew[i] = readULL();
    }
    for (int i = 1; i <= q; ++i) {
        delq[i] = (int)readULL();
        if (delq[i] >= 1 && delq[i] <= m) killed[delq[i]] = true;
    }
    for (int v = 1; v <= n; ++v) {
        par[v] = v; xr[v] = 0; szn[v] = 1; rk[v] = 0; cv[v] = 0;
        mem_[v].clear(); mem_[v].push_back(v);
    }
    root1 = 1;
    cosetSet.clear();
    cosetSet.reserve(16384);
    cosetSet.insert(0ULL);
    static ull ansv[MAXM];
    for (int i = 1; i <= m; ++i) if (!killed[i]) addEdge(i);
    ansv[q] = (1ULL << rk[root1]) * (ull)cosetSet.size() - 1ULL;
    for (int i = q; i >= 1; --i) {
        addEdge(delq[i]);
        ansv[i - 1] = (1ULL << rk[root1]) * (ull)cosetSet.size() - 1ULL;
    }
    {
        string out;
        out.reserve((size_t)(q + 1) * 22);
        char buf[32];
        for (int i = 0; i <= q; ++i) {
            int len = 0;
            ull v = ansv[i];
            if (v == 0) buf[len++] = '0';
            while (v) { buf[len++] = (char)('0' + (int)(v % 10ULL)); v /= 10ULL; }
            for (int j = len - 1; j >= 0; --j) out.push_back(buf[j]);
            out.push_back('\n');
        }
        fwrite(out.data(), 1, out.size(), stdout);
    }
    return 0;
}
