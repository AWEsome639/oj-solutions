/*
 * UOJ #772 - 企鹅的游戏 (penguin game)
 *
 * Model
 * -----
 * Input: T (subtask id, ignored), n, m, then n distinct names s_i,
 *        then m query strings t_j.
 * For each query: c_i = #occurrences of s_i inside t_j (overlaps count),
 *                 V = sum_{i=1..n} 3^{i*c_i} mod 2^32.
 *
 * Since c_i = 0 contributes 3^0 = 1, start with V = n and for every pattern
 * that actually occurs add (3^{i*c_i} - 1) (mod 2^32, so uint32 wraparound).
 *
 * Algorithm
 * ---------
 * 1) Aho-Corasick on all s_i.  Node v <-> string of the trie path.
 *    fail[v] points to the longest proper suffix present in the trie.
 * 2) For a text t the walk visits nodes v_1..v_L.  Occurrences of the pattern
 *    ending at node u == #positions whose node lies in the fail-subtree of u.
 *    So c(u) = subtree sum of visit multiplicities.
 * 3) Doing that with a full fail-tree DFS per query is O(#nodes).  Instead,
 *    per query we build the *virtual tree* of the visited nodes: O(|t| log |t|).
 *    Every terminal (pattern) that occurs lies in exactly one virtual edge
 *    (parent, w], and for all of those the subtree sum equals cnt[w]
 *    (a node with visits in two different child subtrees would itself be an
 *    LCA and hence a virtual node).  Terminals on the path are enumerated
 *    with the "nearest terminal ancestor" chain, whose total length over a
 *    query is the number of distinct patterns occurring -- output sensitive.
 * 4) 3^{i*c} with i*c up to 4e10: ord_{2^32}(3) = 2^30 (checked), so reduce
 *    the exponent mod 2^30 and split it into two 15-bit tables.
 */
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cassert>
#include <algorithm>

static const int MAXNODE = 2000003;
static const int MAXSTR  = 200005;
static const int ALPHA   = 26;

/* ---- Aho-Corasick ------------------------------------------------------ */
static int go[MAXNODE][ALPHA];   /* full transition table, 0 = none       */
static int fl[MAXNODE];          /* fail link                             */
static int dep[MAXNODE];         /* depth (string length)                 */
static int term[MAXNODE];        /* pattern index (1-based) or 0          */
static int nearT[MAXNODE];       /* nearest terminal ancestor incl. self  */

/* ---- fail tree --------------------------------------------------------- */
static int fhead[MAXNODE];       /* first child (-1 = none)               */
static int fnext[MAXNODE];       /* next sibling                          */
static int tin[MAXNODE], tout[MAXNODE];
static int tsz[MAXNODE], heavyC[MAXNODE], chead[MAXNODE];
static int itv[MAXNODE], stk[MAXNODE], cnt[MAXNODE], bfsq[MAXNODE];

/* ---- per query work space --------------------------------------------- */
static uint64_t keybuf[MAXSTR];
static int vnode[MAXSTR], vown[MAXSTR];
static int allv[2 * MAXSTR + 4];
static int vpar[MAXNODE];

/* ---- powers of three mod 2^32, exponent reduced mod 2^30 --------------- */
static uint32_t lo3[1 << 15], hi3[1 << 15];

static inline uint32_t pow3(uint64_t e)
{
    uint64_t r = (uint64_t)lo3[e & 32767] * hi3[(e >> 15) & 32767];
    return (uint32_t)(r & 0xffffffffULL);
}

/* ---- fast input -------------------------------------------------------- */
static char ibuf[1 << 22];
static int ipos = 0, ilen = 0;

static inline int getc_fast(void)
{
    if (ipos == ilen) {
        ilen = (int)fread(ibuf, 1, sizeof(ibuf), stdin);
        ipos = 0;
        if (ilen <= 0) return -1;
    }
    return (unsigned char)ibuf[ipos++];
}

static inline int readInt(void)
{
    int c = getc_fast();
    while (c != -1 && (c < '0' || c > '9')) c = getc_fast();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = getc_fast(); }
    return x;
}

static inline int readWord(char *dst)
{
    int c = getc_fast();
    while (c != -1 && (c < 'a' || c > 'z')) c = getc_fast();
    int n = 0;
    while (c >= 'a' && c <= 'z') { dst[n++] = (char)c; c = getc_fast(); }
    dst[n] = 0;
    return n;
}

/* ---- fast output ------------------------------------------------------- */
static char obuf[1 << 22];
static int opos = 0;

static inline void putU32(uint32_t x)
{
    char tmp[12];
    int k = 0;
    if (x == 0) tmp[k++] = '0';
    while (x) { tmp[k++] = (char)('0' + x % 10); x /= 10; }
    if (opos + k + 1 >= (int)sizeof(obuf)) { fwrite(obuf, 1, opos, stdout); opos = 0; }
    while (k) obuf[opos++] = tmp[--k];
    obuf[opos++] = '\n';
}

/* ---- longest common ancestor on the fail tree (heavy-light) ------------ */
static inline int lca(int u, int v)
{
    while (chead[u] != chead[v]) {
        if (dep[chead[u]] < dep[chead[v]]) v = fl[chead[v]];
        else u = fl[chead[u]];
    }
    return dep[u] < dep[v] ? u : v;
}

int main(void)
{
    /* powers: 3^l for l < 2^15 ; (3^{2^15})^h for h < 2^15 */
    {
        uint32_t x = 1;
        for (int i = 0; i < (1 << 15); i++) { lo3[i] = x; x = (uint32_t)((uint64_t)x * 3u & 0xffffffffULL); }
        uint32_t step = x;             /* 3^{2^15} */
        x = 1;
        for (int i = 0; i < (1 << 15); i++) { hi3[i] = x; x = (uint32_t)((uint64_t)x * step & 0xffffffffULL); }
        assert(pow3(1u) == 3u);
        assert(pow3(1ull << 30) == 1u);  /* ord divides 2^30 */
    }

    int sub = readInt();
    (void)sub;
    int n = readInt();
    int m = readInt();
    assert(n >= 1 && n <= 200000);
    assert(m >= 1 && m <= 200000);

    static char sbuf[MAXSTR];

    /* ---- build trie ---------------------------------------------------- */
    int nodes = 1;                       /* root = 0 */
    memset(fl, 0, sizeof(fl));
    dep[0] = 0; term[0] = 0;

    for (int i = 1; i <= n; i++) {
        int len = readWord(sbuf);
        assert(len >= 1 && len <= 200000);
        int v = 0;
        for (int p = 0; p < len; p++) {
            int c = sbuf[p] - 'a';
            int u = go[v][c];
            if (!u) {
                u = nodes++;
                if (nodes > MAXNODE) { fprintf(stderr, "node overflow\n"); abort(); }
                go[v][c] = u;
                dep[u] = dep[v] + 1;
                term[u] = 0;
            }
            v = u;
        }
        term[v] = i;
    }

    /* ---- BFS: fail links + inherited transitions ----------------------- */
    int qh = 0, qt = 0;
    for (int c = 0; c < ALPHA; c++) {
        int u = go[0][c];
        if (u) { fl[u] = 0; bfsq[qt++] = u; }
    }
    nearT[0] = 0;
    while (qh < qt) {
        int v = bfsq[qh++];
        int f = fl[v];
        nearT[v] = term[v] ? v : nearT[f];
        for (int c = 0; c < ALPHA; c++) {
            int u = go[v][c];
            if (u) {
                fl[u] = go[f][c];
                bfsq[qt++] = u;
            } else {
                go[v][c] = go[f][c];
            }
        }
        if (qt > MAXNODE) { fprintf(stderr, "bfs overflow\n"); abort(); }
    }
    assert(qt == nodes - 1);

    /* ---- fail tree children ------------------------------------------- */
    memset(fhead, 0xff, sizeof(fhead));
    for (int v = 1; v < nodes; v++) { fnext[v] = fhead[fl[v]]; fhead[fl[v]] = v; }

    /* ---- subtree sizes / heavy child (reverse BFS order) --------------- */
    for (int v = 0; v < nodes; v++) { tsz[v] = 1; heavyC[v] = -1; }
    for (int i = qt - 1; i >= 0; i--) {
        int v = bfsq[i];
        int p = fl[v];
        tsz[p] += tsz[v];
        int h = heavyC[p];
        if (h == -1 || tsz[v] > tsz[h]) heavyC[p] = v;
    }

    /* ---- heavy-light chain heads (BFS order = top-down) ---------------- */
    chead[0] = 0;
    for (int i = 0; i < qt; i++) {
        int v = bfsq[i];
        chead[v] = (heavyC[fl[v]] == v) ? chead[fl[v]] : v;
    }

    /* ---- Euler tour of the fail tree (iterative DFS) ------------------- */
    {
        int cur = 0, top = 0;
        stk[0] = 0; itv[0] = fhead[0]; tin[0] = ++cur;
        while (top >= 0) {
            int v = stk[top];
            int e = itv[v];
            if (e == -1) { tout[v] = cur; top--; continue; }
            itv[v] = fnext[e];
            tin[e] = ++cur;
            stk[++top] = e;
            itv[e] = fhead[e];
        }
        assert(cur == nodes);
    }

    /* ---- answer every query ------------------------------------------- */
    for (int qi = 0; qi < m; qi++) {
        int len = readWord(sbuf);
        assert(len >= 1 && len <= 200000);

        /* walk the automaton, remember landing nodes packed by Euler order */
        int v = 0;
        for (int p = 0; p < len; p++) {
            v = go[v][sbuf[p] - 'a'];
            keybuf[p] = ((uint64_t)(uint32_t)tin[v] << 32) | (uint32_t)v;
        }
        std::sort(keybuf, keybuf + len);

        /* distinct landing nodes with multiplicities (already tin-sorted) */
        int k = 0;
        for (int p = 0; p < len; p++) {
            int nd = (int)(keybuf[p] & 0xffffffffu);
            if (k && vnode[k - 1] == nd) vown[k - 1]++;
            else { vnode[k] = nd; vown[k] = 1; k++; }
        }

        /* virtual tree node set = root + landing nodes + LCAs of neighbours */
        int as = 0;
        allv[as++] = 0;
        for (int p = 0; p < k; p++) allv[as++] = vnode[p];
        for (int p = 0; p + 1 < k; p++) allv[as++] = lca(vnode[p], vnode[p + 1]);

        std::sort(allv, allv + as, [](int a, int b) { return tin[a] < tin[b]; });
        as = (int)(std::unique(allv, allv + as) - allv);

        assert(tin[allv[0]] == 1 && allv[0] == 0);

        /* virtual tree parents via a stack of ancestors */
        int top = 0;
        stk[0] = allv[0];
        cnt[allv[0]] = 0;
        for (int p = 1; p < as; p++) {
            int x = allv[p];
            while (!(tin[stk[top]] <= tin[x] && tout[x] <= tout[stk[top]])) top--;
            vpar[x] = stk[top];
            stk[++top] = x;
            cnt[x] = 0;
        }
        for (int p = 0; p < k; p++) cnt[vnode[p]] += vown[p];

        /* subtree sums, children before parents (reverse preorder) */
        for (int p = as - 1; p >= 1; p--) {
            int x = allv[p];
            cnt[vpar[x]] += cnt[x];
        }

        /* every terminal in one virtual segment shares cnt of its bottom */
        uint32_t ans = (uint32_t)n;
        for (int p = as - 1; p >= 1; p--) {
            int x = allv[p];
            int c = cnt[x];
            if (!c) continue;
            int par = vpar[x];
            int u = nearT[x];
            while (u && dep[u] > dep[par]) {
                ans += pow3((uint64_t)(uint32_t)term[u] * (uint32_t)c) - 1u;
                u = nearT[fl[u]];
            }
        }
        putU32(ans);

        for (int p = 0; p < as; p++) cnt[allv[p]] = 0;
    }

    if (opos) fwrite(obuf, 1, opos, stdout);
    return 0;
}
