// Hydro bzoj-P2434 / BZOJ 2434 [Noi2011] Ali the Typewriter
// AC automaton + fail tree (Euler tour) + Fenwick over a DFS of the trie.
//
// ---- derivation -----------------------------------------------------------
// 1. The typed string is exactly a sequence of push(char) / pop() / print().
//    So the groove content is always a trie node of ONE global trie, and every
//    printed pattern is (a copy of) some trie node.  pat[i] = node printed at
//    the i-th 'P' (several patterns may share the same node).
// 2. Occurrences of pattern x inside pattern y are
//        #{ p in [1..|y|] : the string of pat[x] is a suffix of y[1..p] }
//    (overlapping occurrences count).  The node of the prefix y[1..p] is the
//    p-th node of the trie path root -> pat[y].
// 3. In an AC automaton, "string of v is a suffix of string of u" holds iff v
//    is an ancestor of u in the *fail tree* (tree of fail links).  With an
//    Euler tour of the fail tree that is  tin[u] in [tin[v], tout[v]].
//    => answer(x,y) = # { nodes u on the trie path root->pat[y] :
//                          tin[u] in [tin[pat[x]], tout[pat[x]]] }.
// 4. Hence: Euler-tour the fail tree once; then DFS the trie keeping +1 at
//    tin[u] of every node on the current root path; when the DFS stands on
//    pat[y], a Fenwick range sum over [tin[pat[x]], tout[pat[x]]] is the
//    answer of (x,y).  Queries are bucketed by the node pat[y] (offline), so
//    the whole run is O((L + m) log L) time, O(L) memory, L = |typed string|.
//
// All arrays are sized from the real input (L and m), never from a fixed cap.
// ---------------------------------------------------------------------------

#include <cstdio>
#include <cstdlib>
#include <cstring>

static int *ch;                                  // trie, then AC goto table
static int *failArr;                             // fail links
static int *par;                                 // trie parent
static int *thead, *tnxt, *tto, tcnt;            // real trie edges (for the DFS)
static int *fhead, *fnxt, *fto, fcnt;            // fail tree children
static int *tin, *tout, timer;                   // fail tree Euler tour
static int *bit;                                 // Fenwick over Euler positions
static int *pat, pn;                             // pat[k] = node of pattern k
static int *qhead, *qnxt, *qx, *ans;             // queries bucketed by pat[y]
static int *que, *fei, *stk, *tei, *stk2;        // iterative work stacks
static char *s, *outbuf;
static int outlen;

static inline void bitAdd(int i, int v) {
    for (; i <= timer; i += i & -i) bit[i] += v;
}
static inline int bitSum(int i) {
    int r = 0;
    for (; i > 0; i -= i & -i) r += bit[i];
    return r;
}
static inline void answerAtNode(int u) {         // u == pat[y] of the bucket
    for (int qi = qhead[u]; qi; qi = qnxt[qi])
        ans[qi] = bitSum(tout[qx[qi]]) - bitSum(tin[qx[qi]] - 1);
}
static void putInt(int v) {
    char tmp[12];
    int l = 0;
    if (v == 0) tmp[l++] = '0';
    while (v > 0) { tmp[l++] = char('0' + v % 10); v /= 10; }
    while (l > 0) outbuf[outlen++] = tmp[--l];
    outbuf[outlen++] = '\n';
}

int main() {
    s = (char *)malloc(1u << 21);                // typed string, <= 2 MiB
    if (!s) return 0;
    if (scanf("%s", s) != 1) return 0;
    int m;
    if (scanf("%d", &m) != 1) m = 0;

    // ---- capacity: nodes = letters + 1, patterns = #'P' (both <= |s|) ------
    int letters = 0, prints = 0;
    for (int i = 0; s[i]; ++i) {
        if (s[i] >= 'a' && s[i] <= 'z') ++letters;
        else if (s[i] == 'P') ++prints;
    }
    int ncap = letters + 1;
    if (prints > ncap) ncap = prints;             // "aPPPPP" has 1 letter, 5 prints
    size_t cap = (size_t)ncap + 2;

    ch      = (int *)calloc(cap * 26, sizeof(int));
    failArr = (int *)calloc(cap, sizeof(int));
    par     = (int *)calloc(cap, sizeof(int));
    thead   = (int *)calloc(cap, sizeof(int));
    tnxt    = (int *)calloc(cap, sizeof(int));
    tto     = (int *)calloc(cap, sizeof(int));
    fhead   = (int *)calloc(cap, sizeof(int));
    fnxt    = (int *)calloc(cap, sizeof(int));
    fto     = (int *)calloc(cap, sizeof(int));
    tin     = (int *)calloc(cap, sizeof(int));
    tout    = (int *)calloc(cap, sizeof(int));
    bit     = (int *)calloc(cap + 1, sizeof(int));
    pat     = (int *)calloc(cap, sizeof(int));
    qhead   = (int *)calloc(cap, sizeof(int));
    que     = (int *)calloc(cap, sizeof(int));
    fei     = (int *)calloc(cap, sizeof(int));
    stk     = (int *)calloc(cap, sizeof(int));
    tei     = (int *)calloc(cap, sizeof(int));
    stk2    = (int *)calloc(cap, sizeof(int));
    outbuf  = (char *)malloc(((size_t)m * 12 + 16));
    if (!ch || !failArr || !par || !thead || !tnxt || !tto || !fhead || !fnxt ||
        !fto || !tin || !tout || !bit || !pat || !qhead || !que || !fei ||
        !stk || !tei || !stk2 || !outbuf) return 0;

    // ---- 1. build the trie from the press sequence -------------------------
    int nNodes = 1, cur = 0;
    par[0] = -1;
    for (int i = 0; s[i]; ++i) {
        char c = s[i];
        if (c == 'B') {
            if (par[cur] >= 0) cur = par[cur];   // pop; popping empty is a no-op
        } else if (c == 'P') {
            pat[++pn] = cur;                     // print
        } else {
            int d = c - 'a';
            if (ch[(size_t)cur * 26 + d] == 0) {
                ch[(size_t)cur * 26 + d] = nNodes;
                par[nNodes] = cur;
                ++nNodes;
                tto[++tcnt] = nNodes - 1;        // remember the real trie edge
                tnxt[tcnt] = thead[cur];
                thead[cur] = tcnt;
            }
            cur = ch[(size_t)cur * 26 + d];
        }
    }

    // ---- 2. AC fail links; the [26] table becomes a goto table -------------
    int qh = 0, qt = 0;
    for (int d = 0; d < 26; ++d) {
        int v = ch[d];
        if (v) { failArr[v] = 0; que[qt++] = v; }
    }
    while (qh < qt) {
        int u = que[qh++];
        int fu = failArr[u];
        for (int d = 0; d < 26; ++d) {
            int v = ch[(size_t)u * 26 + d];
            if (v) {
                failArr[v] = ch[(size_t)fu * 26 + d];
                que[qt++] = v;
            } else {
                ch[(size_t)u * 26 + d] = ch[(size_t)fu * 26 + d];
            }
        }
    }

    // ---- 3. fail tree + Euler tour (iterative, depth may be 1e5) ----------
    for (int v = 1; v < nNodes; ++v) {
        int f = failArr[v];
        fto[++fcnt] = v;
        fnxt[fcnt] = fhead[f];
        fhead[f] = fcnt;
    }
    timer = 0;
    int sp = 0;
    tin[0] = ++timer;
    fei[0] = fhead[0];
    stk[sp++] = 0;
    while (sp > 0) {
        int u = stk[sp - 1];
        int e = fei[u];
        if (e) {
            fei[u] = fnxt[e];
            int v = fto[e];
            tin[v] = ++timer;
            fei[v] = fhead[v];
            stk[sp++] = v;
        } else {
            tout[u] = timer;
            --sp;
        }
    }

    // ---- 4. read queries, bucket them by pat[y] ---------------------------
    size_t qcap = (size_t)m + 2;
    qnxt = (int *)calloc(qcap, sizeof(int));
    qx   = (int *)calloc(qcap, sizeof(int));
    ans  = (int *)calloc(qcap, sizeof(int));
    if (!qnxt || !qx || !ans) return 0;
    for (int i = 1; i <= m; ++i) {
        int x, y;
        if (scanf("%d %d", &x, &y) != 2) { m = i - 1; break; }
        qx[i] = pat[x];
        qnxt[i] = qhead[pat[y]];
        qhead[pat[y]] = i;
    }

    // ---- 5. DFS the trie; Fenwick marks the current root path -------------
    bitAdd(tin[0], 1);
    answerAtNode(0);
    tei[0] = thead[0];
    int sp2 = 0;
    stk2[sp2++] = 0;
    while (sp2 > 0) {
        int u = stk2[sp2 - 1];
        int e = tei[u];
        if (e) {
            tei[u] = tnxt[e];
            int v = tto[e];
            bitAdd(tin[v], 1);
            answerAtNode(v);
            tei[v] = thead[v];
            stk2[sp2++] = v;
        } else {
            bitAdd(tin[u], -1);
            --sp2;
        }
    }

    for (int i = 1; i <= m; ++i) putInt(ans[i]);
    fwrite(outbuf, 1, (size_t)outlen, stdout);
    return 0;
}
