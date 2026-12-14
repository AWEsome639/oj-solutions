#include <bits/stdc++.h>
using namespace std;

static const int MAXN = 100005;
static const int LOGN = 18;   /* 2^17 > 100000 */

int n, Q;
int head[MAXN], nxt[MAXN * 2], to[MAXN * 2], ewt[MAXN * 2], ecnt;
inline void addEdge(int u, int v, int w) {
    nxt[++ecnt] = head[u]; head[u] = ecnt; to[ecnt] = v; ewt[ecnt] = w;
}

/* ---------- rooted tree: parent / depth / euler ---------- */
int par[MAXN], dep[MAXN], tin[MAXN], ssz[MAXN], ordBuf[MAXN];
int up[LOGN][MAXN];
int stk[MAXN];

void rootTree() {
    int top = 0, timer = 0;
    stk[top++] = 1; par[1] = 0; dep[1] = 0;
    while (top) {
        int u = stk[--top];
        tin[u] = ++timer; ordBuf[timer] = u;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u; dep[v] = dep[u] + 1;
            stk[top++] = v;
        }
    }
    for (int i = 1; i <= n; ++i) ssz[i] = 1;
    for (int i = n; i >= 1; --i) {
        int u = ordBuf[i];
        if (par[u]) ssz[par[u]] += ssz[u];
    }
    for (int i = 1; i <= n; ++i) up[0][i] = par[i];
    for (int k = 1; k < LOGN; ++k)
        for (int i = 1; i <= n; ++i) up[k][i] = up[k - 1][up[k - 1][i]];
}

/* ---------- fenwick over euler positions ---------- */
long long bit[MAXN];
int bitN;
inline void bitAdd(int p, long long v) { for (; p <= bitN; p += p & -p) bit[p] += v; }
inline long long bitSum(int p) { long long s = 0; for (; p > 0; p -= p & -p) s += bit[p]; return s; }
inline long long subtreeW(int u) { return bitSum(tin[u] + ssz[u] - 1) - bitSum(tin[u] - 1); }
/* smallest position whose prefix sum is >= k (k >= 1, k <= total) */
int bitKth(long long k) {
    int pos = 0; long long acc = 0;
    int step = 1;
    while ((step << 1) <= bitN) step <<= 1;
    for (; step; step >>= 1) {
        int np = pos + step;
        if (np <= bitN && acc + bit[np] < k) { pos = np; acc += bit[np]; }
    }
    return pos + 1;
}

/* ---------- centroid decomposition tree ---------- */
int parC[MAXN];
int remv[MAXN];
int sub2[MAXN], tmpPar[MAXN];
int bstk[MAXN], bord[MAXN], bq2[MAXN], bdq[MAXN], visTok[MAXN], curTok;
vector<pair<int, int> > chain_[MAXN];   /* (centroid, dist) top-down, last element == the node itself */
int rootC;
long long W[MAXN], D[MAXN], D2[MAXN];

int calcSize(int root) {
    int top = 0, cnt = 0;
    bstk[top++] = root; tmpPar[root] = 0;
    while (top) {
        int u = bstk[--top];
        bord[cnt++] = u;
        sub2[u] = 1;
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (remv[v] || v == tmpPar[u]) continue;
            tmpPar[v] = u;
            bstk[top++] = v;
        }
    }
    for (int i = cnt - 1; i > 0; --i) {
        int u = bord[i];
        sub2[tmpPar[u]] += sub2[u];
    }
    return cnt;
}

int findCentroid(int root, int total) {
    int c = root;
    for (;;) {
        int nx = -1;
        for (int e = head[c]; e; e = nxt[e]) {
            int v = to[e];
            if (remv[v] || tmpPar[v] != c) continue;
            if (sub2[v] > total / 2) { nx = v; break; }
        }
        if (nx == -1) return c;
        c = nx;
    }
}

void bfsDist(int c) {
    ++curTok;
    int top = 0;
    bq2[top] = c; bdq[top] = 0; visTok[c] = curTok; ++top;
    while (top) {
        --top;
        int u = bq2[top], d = bdq[top];
        chain_[u].push_back(make_pair(c, d));
        for (int e = head[u]; e; e = nxt[e]) {
            int v = to[e];
            if (remv[v] || visTok[v] == curTok) continue;
            visTok[v] = curTok;
            bq2[top] = v; bdq[top] = d + ewt[e]; ++top;
        }
    }
}

int cstkNode[MAXN], cstkPar[MAXN], ctop;

void buildCentroid() {
    ctop = 0;
    cstkNode[ctop] = 1; cstkPar[ctop] = 0; ++ctop;
    while (ctop) {
        --ctop;
        int r = cstkNode[ctop], p = cstkPar[ctop];
        int total = calcSize(r);
        int c = findCentroid(r, total);
        parC[c] = p;
        bfsDist(c);
        remv[c] = 1;
        if (p == 0) rootC = c;
        for (int e = head[c]; e; e = nxt[e]) {
            int v = to[e];
            if (remv[v]) continue;
            cstkNode[ctop] = v; cstkPar[ctop] = c; ++ctop;
        }
    }
}

inline void update(int u, long long e) {
    if (e == 0) return;
    vector<pair<int, int> > &ch = chain_[u];
    int m = (int)ch.size();
    for (int j = 0; j < m; ++j) {
        int c = ch[j].first;
        long long d = ch[j].second;
        W[c] += e;
        D[c] += e * d;
        if (j > 0) D2[c] += e * (long long)ch[j - 1].second;
    }
}

long long costOf(int x) {
    vector<pair<int, int> > &ch = chain_[x];
    int m = (int)ch.size();
    long long res = D[x];
    for (int j = 0; j + 1 < m; ++j) {
        int cj = ch[j].first;
        long long dj = ch[j].second;
        int deeper = ch[j + 1].first;
        res += (W[cj] - W[deeper]) * dj + (D[cj] - D2[deeper]);
    }
    return res;
}

/* deepest ancestor of y whose subtree weight is >= need */
int findMedian(int y, long long need) {
    if (subtreeW(y) >= need) return y;
    int cur = y;
    for (int k = LOGN - 1; k >= 0; --k) {
        int a = up[k][cur];
        if (a && subtreeW(a) < need) cur = a;
    }
    return par[cur];
}

static char ibuf[1 << 22];
static size_t ipos = 0, ilen = 0;
inline int gc() {
    if (ipos == ilen) {
        ilen = fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen == 0) return -1;
    }
    return ibuf[ipos++];
}
inline long long readInt() {
    int c = gc();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = gc();
    int sign = 1;
    if (c == '-') { sign = -1; c = gc(); }
    long long x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x * sign;
}

int main() {
    n = (int)readInt();
    Q = (int)readInt();
    if (n <= 0) return 0;
    for (int i = 1; i < n; ++i) {
        int a = (int)readInt(), b = (int)readInt(), c = (int)readInt();
        addEdge(a, b, c);
        addEdge(b, a, c);
    }
    rootTree();
    bitN = n;
    buildCentroid();

    string out;
    out.reserve((size_t)Q * 6);
    char buf[32];
    long long tot = 0;
    for (int i = 0; i < Q; ++i) {
        int u = (int)readInt();
        long long e = readInt();
        if (e != 0) {
            bitAdd(tin[u], e);
            tot += e;
        }
        update(u, e);
        int len = 0;
        if (tot == 0) {
            buf[len++] = '0';
        } else {
            long long need = (tot + 1) / 2;
            int pos = bitKth(need);
            int y = ordBuf[pos];
            int x = findMedian(y, need);
            long long ans = costOf(x);
            char tmp[32]; int t = 0;
            if (ans == 0) buf[len++] = '0';
            else {
                while (ans > 0) { tmp[t++] = (char)('0' + (int)(ans % 10)); ans /= 10; }
                while (t > 0) buf[len++] = tmp[--t];
            }
        }
        buf[len++] = '\n';
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
