#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 100000 + 5;
static const int MAXM = 1000000 + 5;

static int head[MAXN], to[MAXM], nxt[MAXM];
static int rhead[MAXN], rto[MAXM], rnxt[MAXM];
static int ec = 0;
static int arrIdx[MAXN], revIdx[MAXN], parIdx[MAXN];
static int semi[MAXN], idom[MAXN], ancestor[MAXN], label[MAXN];
static int bhead[MAXN], bnext[MAXN], evalPath[MAXN];
static int weight[MAXN];
static char marked[MAXN];

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static inline char gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    return ibuf[ipos++];
}
static inline int readInt() {
    char c = gc();
    while (c < '0' || c > '9') { if (c == 0) return 0; c = gc(); }
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

static inline int evalLT(int v) {
    if (ancestor[v] == 0) return v;
    int top = 0;
    int x = v;
    while (ancestor[ancestor[x]] != 0) {
        evalPath[top++] = x;
        x = ancestor[x];
    }
    for (int idx = top - 1; idx >= 0; idx--) {
        int y = evalPath[idx];
        int a = ancestor[y];
        if (semi[label[a]] < semi[label[y]]) label[y] = label[a];
        ancestor[y] = ancestor[a];
    }
    int a = ancestor[v];
    if (a != 0 && semi[label[a]] < semi[label[v]]) return label[a];
    return label[v];
}

int main() {
    int n = readInt(), m = readInt(), q = readInt();
    if (n <= 0) return 0;
    weight[1] = 1000000000;
    for (int i = 2; i <= n; i++) weight[i] = readInt();
    for (int i = 1; i <= n; i++) { head[i] = rhead[i] = -1; }
    for (int i = 0; i < m; i++) {
        int u = readInt(), v = readInt();
        to[ec] = v; nxt[ec] = head[u]; head[u] = ec;
        rto[ec] = u; rnxt[ec] = rhead[v]; rhead[v] = ec;
        ec++;
    }
    for (int i = 0; i < q; i++) { int x = readInt(); marked[x] = 1; }
    // iterative DFS from 1
    int T = 1;
    arrIdx[1] = 1; revIdx[1] = 1; parIdx[1] = 0;
    semi[1] = label[1] = 1; ancestor[1] = 0;
    static int iterEdge[MAXN], stk[MAXN];
    int sp = 0;
    iterEdge[1] = head[1];
    stk[sp++] = 1;
    while (sp > 0) {
        int u = stk[sp - 1];
        int &e = iterEdge[u];
        if (e == -1) { sp--; continue; }
        int v = to[e]; e = nxt[e];
        if (arrIdx[v] == 0) {
            ++T;
            arrIdx[v] = T; revIdx[T] = v; parIdx[T] = arrIdx[u];
            semi[T] = label[T] = T; ancestor[T] = 0;
            iterEdge[v] = head[v];
            stk[sp++] = v;
        }
    }
    for (int i = 1; i <= T; i++) { bhead[i] = -1; idom[i] = 0; }
    for (int i = T; i >= 2; i--) {
        int u = revIdx[i];
        int bestSemi = i;
        for (int e = rhead[u]; e != -1; e = rnxt[e]) {
            int v = rto[e];
            int j = arrIdx[v];
            if (j == 0) continue;
            int eidx = (ancestor[j] == 0) ? j : evalLT(j);
            if (semi[eidx] < bestSemi) bestSemi = semi[eidx];
        }
        semi[i] = bestSemi;
        bnext[i] = bhead[bestSemi]; bhead[bestSemi] = i;
        int p = parIdx[i];
        ancestor[i] = p;
        int v = bhead[p];
        bhead[p] = -1;
        while (v != -1) {
            int nv = bnext[v];
            int eidx = (ancestor[v] == 0) ? v : evalLT(v);
            if (semi[eidx] < semi[v]) idom[v] = eidx;
            else idom[v] = p;
            v = nv;
        }
    }
    for (int i = 2; i <= T; i++) {
        if (idom[i] != semi[i]) idom[i] = idom[idom[i]];
    }
    // DP on dominator tree in descending dfs index (idom[i] < i)
    const ll BIG = (1LL << 60);
    vector<ll> sumChild(T + 1, 0);
    for (int i = T; i >= 2; i--) {
        int u = revIdx[i];
        ll f;
        if (marked[u]) f = weight[u];
        else {
            f = sumChild[i];
            if ((ll)weight[u] < f) f = weight[u];
        }
        sumChild[idom[i]] += f;
    }
    ll ans;
    if (marked[revIdx[1]]) ans = BIG;
    else ans = sumChild[1];
    printf("%lld\n", ans);
    return 0;
}
