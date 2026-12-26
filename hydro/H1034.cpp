#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
static const int MAXN = 100000 + 5;
static const int SEGMAX = 1 << 19;

static ull sf0[SEGMAX], sf1[SEGMAX], sb0[SEGMAX], sb1[SEGMAX];
static int head[MAXN], to[2 * MAXN], nxt[2 * MAXN], ecnt = 0;
static int par[MAXN], dep[MAXN], sz[MAXN], heavy[MAXN], top[MAXN], dfn[MAXN], revPos[MAXN];
static int nodeOp[MAXN]; static ull nodeVal[MAXN];
static int orderArr[MAXN];
static int segS;
static ull ALL;

static const int BUFSIZE = 1 << 20;
static char ibuf[BUFSIZE];
static int ipos = 0, ilen = 0;
static inline char gc() {
    if (ipos >= ilen) { ilen = (int)fread(ibuf, 1, BUFSIZE, stdin); ipos = 0; if (ilen == 0) return 0; }
    return ibuf[ipos++];
}
static inline int readInt() {
    char c = gc();
    while (c < '0' || c > '9') c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}
static inline ull readULL() {
    char c = gc();
    while (c < '0' || c > '9') c = gc();
    ull x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (ull)(c - '0'); c = gc(); }
    return x;
}

static inline void setLeaf(int idx, int op, ull val) {
    val &= ALL;
    if (op == 1) { sf0[idx] = 0; sf1[idx] = val; }
    else if (op == 2) { sf0[idx] = val; sf1[idx] = ALL; }
    else { sf0[idx] = val; sf1[idx] = ALL ^ val; }
    sb0[idx] = sf0[idx]; sb1[idx] = sf1[idx];
}
static inline void pull(int i) {
    int l = i << 1, r = l | 1;
    ull a0 = sf0[l], a1 = sf1[l], c0 = sf0[r], c1 = sf1[r];
    sf0[i] = (a0 & c1) | (~a0 & c0);
    sf1[i] = (a1 & c1) | (~a1 & c0);
    ull p0 = sb0[r], p1 = sb1[r], q0 = sb0[l], q1 = sb1[l];
    sb0[i] = (p0 & q1) | (~p0 & q0);
    sb1[i] = (p1 & q1) | (~p1 & q0);
}
static inline void updatePoint(int pos, int op, ull val) {
    int p = segS + pos - 1;
    setLeaf(p, op, val);
    for (p >>= 1; p; p >>= 1) pull(p);
}
static inline void composePair(ull a0, ull a1, ull b0, ull b1, ull& c0, ull& c1) {
    c0 = (a0 & b1) | (~a0 & b0);
    c1 = (a1 & b1) | (~a1 & b0);
}
static inline void queryForward(int l, int r, ull& out0, ull& out1) {
    int L = segS + l - 1, R = segS + r - 1;
    ull l0 = 0, l1 = ALL, r0 = 0, r1 = ALL;
    while (L <= R) {
        if (L & 1) {
            ull c0, c1;
            composePair(l0, l1, sf0[L], sf1[L], c0, c1);
            l0 = c0; l1 = c1;
            L++;
        }
        if (!(R & 1)) {
            ull c0, c1;
            composePair(sf0[R], sf1[R], r0, r1, c0, c1);
            r0 = c0; r1 = c1;
            R--;
        }
        L >>= 1; R >>= 1;
    }
    composePair(l0, l1, r0, r1, out0, out1);
}
static inline void queryBackward(int l, int r, ull& out0, ull& out1) {
    int L = segS + l - 1, R = segS + r - 1;
    ull l0 = 0, l1 = ALL, r0 = 0, r1 = ALL;
    while (L <= R) {
        if (L & 1) {
            ull c0, c1;
            composePair(sb0[L], sb1[L], l0, l1, c0, c1);
            l0 = c0; l1 = c1;
            L++;
        }
        if (!(R & 1)) {
            ull c0, c1;
            composePair(r0, r1, sb0[R], sb1[R], c0, c1);
            r0 = c0; r1 = c1;
            R--;
        }
        L >>= 1; R >>= 1;
    }
    composePair(r0, r1, l0, l1, out0, out1);
}

static inline ull maximizeValue(ull f0, ull f1, ull z, int k) {
    if (k == 0) return 0;
    ull freeBits = f0 | f1;
    ull ans = 0, cur = 0;
    for (int b = k - 1; b >= 0; b--) {
        ull bit = 1ULL << b;
        if (z & bit) {
            ull lowmask = bit - 1;
            ull cand = cur | (f0 & bit) | (freeBits & lowmask);
            if (cand > ans) ans = cand;
            if (f1 & bit) cur |= bit;
        } else {
            if (f0 & bit) cur |= bit;
        }
    }
    if (cur > ans) ans = cur;
    return ans;
}

int main() {
    int n = readInt(), m = readInt(), k = readInt();
    if (n <= 0) return 0;
    ALL = (k >= 64) ? ~0ULL : ((k == 0) ? 0ULL : ((1ULL << k) - 1));
    for (int i = 1; i <= n; i++) {
        int op = readInt();
        ull v = readULL();
        nodeOp[i] = op; nodeVal[i] = v & ALL;
    }
    for (int i = 0; i <= n; i++) head[i] = -1;
    for (int i = 0; i < n - 1; i++) {
        int x = readInt(), y = readInt();
        to[ecnt] = y; nxt[ecnt] = head[x]; head[x] = ecnt++;
        to[ecnt] = x; nxt[ecnt] = head[y]; head[y] = ecnt++;
    }
    // iterative DFS order
    orderArr[0] = 1;
    int ocnt = 1;
    par[1] = 0; dep[1] = 0;
    for (int idx = 0; idx < ocnt; idx++) {
        int u = orderArr[idx];
        for (int e = head[u]; e != -1; e = nxt[e]) {
            int v = to[e];
            if (v == par[u]) continue;
            par[v] = u;
            dep[v] = dep[u] + 1;
            orderArr[ocnt++] = v;
        }
    }
    for (int i = 1; i <= n; i++) { sz[i] = 1; heavy[i] = 0; }
    for (int i = n - 1; i >= 1; i--) {
        int u = orderArr[i];
        int p = par[u];
        sz[p] += sz[u];
        if (heavy[p] == 0 || sz[u] > sz[heavy[p]]) heavy[p] = u;
    }
    // HLD
    int timer = 0;
    int stk[MAXN], sp = 0;
    stk[sp++] = 1;
    while (sp > 0) {
        int h = stk[--sp];
        for (int v = h; v != 0; v = heavy[v]) {
            top[v] = h;
            dfn[v] = ++timer;
            revPos[timer] = v;
            for (int e = head[v]; e != -1; e = nxt[e]) {
                int w = to[e];
                if (par[w] == v && w != heavy[v]) stk[sp++] = w;
            }
        }
    }
    // seg tree
    segS = 1; while (segS < n) segS <<= 1;
    for (int i = segS; i < segS + segS; i++) { sf0[i] = 0; sf1[i] = ALL; sb0[i] = 0; sb1[i] = ALL; }
    for (int pos = 1; pos <= n; pos++) {
        int u = revPos[pos];
        setLeaf(segS + pos - 1, nodeOp[u], nodeVal[u]);
    }
    for (int i = segS - 1; i >= 1; i--) pull(i);

    string out;
    out.reserve((size_t)m * 12);
    char buf[32];
    for (int qi = 0; qi < m; qi++) {
        int op = readInt(), x = readInt(), y = readInt();
        ull z = readULL();
        if (op == 1) {
            int u = x, v = y;
            ull L0 = 0, L1 = ALL, R0 = 0, R1 = ALL;
            while (top[u] != top[v]) {
                if (dep[top[u]] >= dep[top[v]]) {
                    ull s0, s1;
                    queryBackward(dfn[top[u]], dfn[u], s0, s1);
                    ull c0, c1;
                    composePair(L0, L1, s0, s1, c0, c1);
                    L0 = c0; L1 = c1;
                    u = par[top[u]];
                } else {
                    ull s0, s1;
                    queryForward(dfn[top[v]], dfn[v], s0, s1);
                    ull c0, c1;
                    composePair(s0, s1, R0, R1, c0, c1);
                    R0 = c0; R1 = c1;
                    v = par[top[v]];
                }
            }
            if (dep[u] >= dep[v]) {
                ull s0, s1;
                queryBackward(dfn[v], dfn[u], s0, s1);
                ull c0, c1;
                composePair(L0, L1, s0, s1, c0, c1);
                L0 = c0; L1 = c1;
            } else {
                ull s0, s1;
                queryForward(dfn[u], dfn[v], s0, s1);
                ull c0, c1;
                composePair(s0, s1, R0, R1, c0, c1);
                R0 = c0; R1 = c1;
            }
            ull f0, f1;
            composePair(L0, L1, R0, R1, f0, f1);
            ull ans = maximizeValue(f0, f1, z & ALL, k);
            int len = snprintf(buf, sizeof(buf), "%llu\n", ans);
            out.append(buf, len);
        } else {
            int pos = dfn[x];
            nodeOp[x] = y; nodeVal[x] = z & ALL;
            updatePoint(pos, y, z);
        }
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
