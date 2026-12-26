#pragma GCC optimize("O3","unroll-loops")
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MAXN = 200000 + 5;
static const int MAXS = 400000 + 5;
static const int LOG = 19;

static int nxtState[MAXS][26];
static int linkArr[MAXS], lenArr[MAXS], posArr[MAXS];
static int up[LOG][MAXS];
static int prefState[MAXN];
static int childHead[MAXS], sibNext[MAXS];
static int headQ[MAXS], qnxt[MAXN], ql[MAXN], qr[MAXN], qD[MAXN], qid[MAXN];
static ll ansQ[MAXN];
static int qst[MAXS];
static ll fenE2[MAXN], fenAdj[MAXN];
static unsigned long long bitsW[(MAXN >> 6) + 4];
static ll eulerArr[MAXS];
static int tinArr[MAXS], subCnt[MAXS];

static int N, Q;

static inline void fenAdd(ll* bit, int i, ll v) {
    for (; i <= N; i += i & -i) bit[i] += v;
}
static inline ll fenSum(ll* bit, int i) {
    ll r = 0;
    for (; i > 0; i -= i & -i) r += bit[i];
    return r;
}
static inline void setBit(int x) { bitsW[x >> 6] |= 1ULL << (x & 63); }
static inline void clrBit(int x) { bitsW[x >> 6] &= ~(1ULL << (x & 63)); }
// smallest active position strictly > x
static inline int findNext(int x) {
    int w = x >> 6, b = x & 63;
    unsigned long long mask;
    if (b == 63) mask = 0;
    else mask = bitsW[w] & (~0ULL << (b + 1));
    int maxw = (N >> 6) + 1;
    while (mask == 0) {
        w++;
        if (w > maxw) return 0;
        mask = bitsW[w];
    }
    return (w << 6) + __builtin_ctzll(mask);
}
// largest active position strictly < x
static inline int findPrev(int x) {
    int w = x >> 6, b = x & 63;
    unsigned long long mask;
    if (b == 0) mask = 0;
    else mask = bitsW[w] & ((1ULL << b) - 1);
    while (mask == 0) {
        if (w == 0) return 0;
        w--;
        mask = bitsW[w];
    }
    return (w << 6) + (63 - __builtin_clzll(mask));
}
static inline void insertPos(int x) {
    int pr = findPrev(x);
    int nx = findNext(x);
    if (nx) fenAdd(fenAdj, nx, 1LL * nx * (x - pr));
    fenAdd(fenAdj, x, 1LL * x * pr);
    fenAdd(fenE2, x, 1LL * x * x);
    setBit(x);
}
static inline void removePos(int x) {
    int pr = findPrev(x);
    int nx = findNext(x);
    if (nx) fenAdd(fenAdj, nx, 1LL * nx * (pr - x));
    fenAdd(fenAdj, x, -1LL * x * pr);
    fenAdd(fenE2, x, -1LL * x * x);
    clrBit(x);
}

int main() {
    static char S[MAXN];
    if (scanf("%s", S) != 1) return 0;
    N = (int)strlen(S);
    scanf("%d", &Q);
    // build suffix automaton
    int sz = 1, last = 0;
    linkArr[0] = -1;
    for (int i = 1; i <= N; i++) {
        int c = S[i - 1] - 'a';
        int cur = sz++;
        lenArr[cur] = lenArr[last] + 1;
        posArr[cur] = i;
        int p = last;
        while (p != -1 && !nxtState[p][c]) { nxtState[p][c] = cur; p = linkArr[p]; }
        if (p == -1) linkArr[cur] = 0;
        else {
            int q = nxtState[p][c];
            if (lenArr[p] + 1 == lenArr[q]) linkArr[cur] = q;
            else {
                int clone = sz++;
                lenArr[clone] = lenArr[p] + 1;
                memcpy(nxtState[clone], nxtState[q], sizeof(nxtState[q]));
                linkArr[clone] = linkArr[q];
                posArr[clone] = 0;
                while (p != -1 && nxtState[p][c] == q) { nxtState[p][c] = clone; p = linkArr[p]; }
                linkArr[q] = linkArr[cur] = clone;
            }
        }
        last = cur;
        prefState[i] = cur;
    }
    int M = sz;
    // binary lifting
    for (int v = 0; v < M; v++) up[0][v] = linkArr[v];
    for (int k = 1; k < LOG; k++) {
        for (int v = 0; v < M; v++) {
            int a = up[k - 1][v];
            up[k][v] = (a == -1) ? -1 : up[k - 1][a];
        }
    }
    // build link tree children
    for (int v = 0; v < M; v++) { childHead[v] = -1; headQ[v] = -1; }
    for (int v = 1; v < M; v++) {
        int p = linkArr[v];
        sibNext[v] = childHead[p];
        childHead[p] = v;
    }
    // read and attach queries
    for (int qi = 0; qi < Q; qi++) {
        int a, b, c, d;
        scanf("%d %d %d %d", &a, &b, &c, &d);
        int L = b - a + 1;
        int l = c + L - 1;
        int r = d;
        if (l > r) { ansQ[qi] = 0; qid[qi] = -1; continue; }
        int st = prefState[b];
        for (int k = LOG - 1; k >= 0; k--) {
            int anc = up[k][st];
            if (anc != -1 && lenArr[anc] >= L) st = anc;
        }
        ql[qi] = l; qr[qi] = r; qD[qi] = d + 1;
        qnxt[qi] = headQ[st];
        headQ[st] = qi;
    }
    // counting sort states by len
    static int cntLen[MAXN];
    for (int v = 0; v < M; v++) cntLen[lenArr[v]]++;
    for (int i = 1; i <= N; i++) cntLen[i] += cntLen[i - 1];
    static int ordSt[MAXS];
    for (int v = M - 1; v >= 0; v--) ordSt[--cntLen[lenArr[v]]] = v;
    // subtree position weights & heavy child & state count
    static int subPos[MAXS], heavy[MAXS];
    for (int v = 0; v < M; v++) { subPos[v] = posArr[v] > 0 ? 1 : 0; heavy[v] = -1; subCnt[v] = 1; }
    for (int idx = M - 1; idx > 0; idx--) {
        int v = ordSt[idx];
        int p = linkArr[v];
        subCnt[p] += subCnt[v];
        if (subPos[v] > (heavy[p] == -1 ? 0 : subPos[heavy[p]])) heavy[p] = v;
        subPos[p] += subPos[v];
    }
    // euler preorder of link tree (subtree contiguous)
    {
        static int stk[MAXS];
        int top = 0;
        stk[top++] = 0;
        int ecnt = 0;
        while (top > 0) {
            int u = stk[--top];
            tinArr[u] = ecnt;
            eulerArr[ecnt++] = u;
            for (int c = childHead[u]; c != -1; c = sibNext[c]) stk[top++] = c;
        }
    }
    // iterative DSU on tree
    struct Frame { int u; int cptr; unsigned char phase; unsigned char keep; };
    static Frame fs[MAXS];
    int fsz = 0;
    fs[fsz++] = {0, childHead[0], 0, 1};
    while (fsz > 0) {
        int top = fsz - 1;
        int u = fs[top].u;
        if (fs[top].phase == 0) {
            int c = fs[top].cptr;
            while (c != -1 && c == heavy[u]) c = sibNext[c];
            if (c != -1) {
                fs[top].cptr = sibNext[c];
                fs[fsz++] = {c, childHead[c], 0, 0};
            } else fs[top].phase = 1;
        } else if (fs[top].phase == 1) {
            fs[top].phase = 2;
            int h = heavy[u];
            if (h != -1) fs[fsz++] = {h, childHead[h], 0, 1};
        } else if (fs[top].phase == 2) {
            // add light subtrees
            for (int c = childHead[u]; c != -1; c = sibNext[c]) {
                if (c == heavy[u]) continue;
                int end = tinArr[c] + subCnt[c];
                for (int z = tinArr[c]; z < end; z++) {
                    int w = (int)eulerArr[z];
                    if (posArr[w]) insertPos(posArr[w]);
                }
            }
            if (posArr[u]) insertPos(posArr[u]);
            // answer queries at u
            for (int qi = headQ[u]; qi != -1; qi = qnxt[qi]) {
                int l = ql[qi], r = qr[qi], D = qD[qi];
                int e1 = findNext(l - 1);
                if (e1 == 0 || e1 > r) { ansQ[qi] = 0; continue; }
                int ek = findPrev(r + 1);
                int prevE1 = findPrev(e1);
                ll sumE2 = fenSum(fenE2, r) - fenSum(fenE2, l - 1);
                ll sumAdj = fenSum(fenAdj, r) - fenSum(fenAdj, l - 1);
                ll bracket = sumE2 - 1LL * (l - 1) * e1 - sumAdj + 1LL * e1 * prevE1;
                ll res = 1LL * D * (ek - l + 1) - bracket;
                ansQ[qi] = res;
            }
            fs[top].phase = 3;
        } else {
            int keep = fs[top].keep;
            if (!keep) {
                int end = tinArr[u] + subCnt[u];
                for (int z = tinArr[u]; z < end; z++) {
                    int w = (int)eulerArr[z];
                    if (posArr[w]) removePos(posArr[w]);
                }
            }
            fsz--;
        }
    }
    for (int i = 0; i < Q; i++) printf("%lld\n", ansQ[i]);
    return 0;
}
