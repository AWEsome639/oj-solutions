// UOJ #84 【UR #7】水题走四方
// Model (verified): two clones both start at root; only downward moves; teleport = merge.
// One clone ("body") walks a downward spine; the other ("clone") sweeps side leaves,
// teleporting back to the body's position. DP over "next meeting node", collapsed with
// long-chain decomposition + monotone stack => O(n) time, O(n) memory.
#include <cstdio>
#include <cstdlib>

typedef long long ll;
static const int MAXN = 5000000 + 5;

static int n;
static int par[MAXN];      // p[v]
static int dep[MAXN];      // depth, dep[0] = -1
static int deg[MAXN];      // number of children
static int mxdep[MAXN];    // deepest leaf depth in subtree
static int leaves[MAXN];   // number of leaves in subtree
static int heavy[MAXN];    // child whose subtree holds the deepest leaf
static int sidemax[MAXN];  // max mxdep over light children
static int stk[MAXN];      // monotone stack of pending key points
static int chainTop[MAXN];
static int cnt[MAXN];
static int ord[MAXN];
static ll best[MAXN];      // best "saved time" (answers printed as totalLeafDepth - best[1])
static char s[2 * MAXN + 4];

static char ibuf[1 << 20];
static int ipos = 0, ilen = 0;
static inline int rd() {
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline void relax(int u, int v) {
    ll cand = best[v] + (ll)(dep[v] - dep[u]) * (ll)(leaves[v] - (deg[u] == 1 ? 1 : 0));
    if (cand > best[u]) best[u] = cand;
}

int main() {
    int ch = rd();
    while (ch != -1 && (ch < '0' || ch > '9')) ch = rd();
    if (ch == -1) return 0;                    // empty input: nothing to answer
    long long nn = 0;
    while (ch >= '0' && ch <= '9') {
        nn = nn * 10 + (ch - '0');
        if (nn > 5000000LL) abort();           // n out of stated range
        ch = rd();
    }
    if (nn < 1) abort();
    n = (int)nn;
    int need = 2 * n;
    for (int i = 0; i < need; i++) {
        while (ch != -1 && ch != '(' && ch != ')') ch = rd();
        if (ch == -1) abort();                 // string shorter than 2n
        s[i] = (char)ch;
        ch = rd();
    }
    while (ch != -1) {                         // reject trailing bracket junk / extra tokens
        if (ch == '(' || ch == ')') abort();
        ch = rd();
    }
    dep[0] = -1;
    int v = 0, tot = 0;
    for (int i = 0; i < need; i++) {
        if (s[i] == '(') {
            if (tot >= n) abort();             // more than n nodes
            ++tot;
            par[tot] = v;
            dep[tot] = dep[v] + 1;
            v = tot;
        } else {
            if (v == 0) abort();               // unbalanced: ')' with empty stack
            int x = par[v];
            deg[x]++;
            v = x;
        }
    }
    if (tot != n || v != 0) abort();           // not a single well-formed tree
    ll totalLeafDepth = 0;
    for (int i = n; i >= 1; i--) {
        mxdep[i] = dep[i];
        leaves[i] = (deg[i] == 0);
        totalLeafDepth += (ll)leaves[i] * dep[i];
    }
    for (int i = n; i >= 2; i--) {
        if (mxdep[par[i]] < mxdep[i]) {
            mxdep[par[i]] = mxdep[i];
            heavy[par[i]] = i;
        }
        leaves[par[i]] += leaves[i];
    }
    chainTop[1] = 1;
    for (int i = 2; i <= n; i++) {
        if (heavy[par[i]] == i) {
            chainTop[i] = chainTop[par[i]];
        } else {
            chainTop[i] = i;
            if (mxdep[i] > sidemax[par[i]]) sidemax[par[i]] = mxdep[i];
        }
    }
    for (int i = 1; i <= n; i++) cnt[chainTop[i]]++;
    for (int i = 1; i <= n; i++) cnt[i] += cnt[i - 1];
    for (int i = n; i >= 1; i--) ord[cnt[chainTop[i]]--] = i;
    int top = 0;
    for (int i = n; i >= 1; i--) {
        int u = ord[i];
        if (heavy[u]) {
            if (sidemax[u] == 0) {
                relax(u, heavy[u]);
            } else {
                while (top > 0 && dep[stk[top - 1]] <= sidemax[u]) relax(u, stk[--top]);
            }
        }
        stk[top++] = u;
        if (heavy[par[u]] != u) {
            while (top > 0) relax(par[u], stk[--top]);
        }
    }
    printf("%lld\n", totalLeafDepth - best[1]);
    return 0;
}
