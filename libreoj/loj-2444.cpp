// ===========================================================================
//  LibreOJ #2444  "NOI2011"  A Li's Typewriter
//  (displayId = 2444, meta.id = 2444; statement: loj2444_statement.md)
//  Language: C++14.  No file IO, no special judge, checker = lines.
// ---------------------------------------------------------------------------
//  STATEMENT (compressed)
//  The first line is a sequence of operations on a "typewriter slot":
//    'a'..'z' : append a letter to the slot,
//    'B'      : delete the last letter,
//    'P'      : print the current slot as a new line (the slot is unchanged).
//  The printed strings are numbered 1..n.  Then m queries (x, y) ask:
//    how many times does the x-th printed string occur in the y-th one.
//  Limits: first line length <= 1e5, n <= 1e5, m <= 1e5, time 1 s, mem 256 MiB.
// ---------------------------------------------------------------------------
//  IDEA (AC automaton + fail tree + Euler tour + Fenwick, offline)
// ---------------------------------------------------------------------------
//  Build the trie of all strings ever typed, in the natural way:
//    letter -> walk/create a child, 'B' -> parent, 'P' -> mark current node.
//  Let s_u be the string spelled by the path root -> u.  Let fail[] be the
//  usual AC-automaton fail link over this trie (fail[root] = root).
//
//  Lemma 1 (fail chain = suffixes).
//    For every node u, walking u, fail[u], fail[fail[u]], ... visits exactly
//    the nodes v such that s_v is a suffix of s_u, each once, in strictly
//    decreasing order of |s_v|, ending at the root.
//    Proof.  By the definition of fail, s_fail[u] is the longest proper
//    suffix of s_u that is itself a trie node, and every suffix of s_u that
//    is a trie node and shorter than s_fail[u] is a suffix of s_fail[u];
//    induction on |s_u| gives the statement.  (The trie is prefix-closed,
//    so every suffix that is a trie node appears on the chain.)
//
//  Lemma 2 (suffix <=> ancestor in the fail tree).
//    Let T_f be the tree with edges fail[v] -> v.  For nodes x, u:
//        s_x is a suffix of s_u   <=>   x is an ancestor of u in T_f
//                                         (ancestor includes u itself).
//    Proof.  Immediate from Lemma 1: the fail chain of u is exactly the
//    root-to-u path in T_f.
//
//  Lemma 3 (occurrences = path nodes inside a subtree).
//    An occurrence of s_x in s_y ending at position p means that s_x is a
//    suffix of the prefix y[1..p].  That prefix is the string of the p-th
//    node u_p on the trie path root -> node(y).  Hence
//        answer(x, y) = #{ u on root->node(y) in the trie :
//                          s_x is a suffix of s_u }
//                     = #{ u on root->node(y) : u is in the fail subtree
//                                               of node(x) }.
//    Proof.  First equality: occurrence <-> ending position.  Second:
//    Lemma 2 rewrites "suffix of s_u" as "in the fail subtree of x".
//
//  Algorithm.
//    1. Build the trie while reading the operation string; remember the
//       node of every printed string.  N = number of trie nodes.
//    2. Build fail[] with a BFS and complete the trie into a goto table
//       (trie[u][c] = the state after reading c from u).  The ORIGINAL trie
//       edges are saved in an adjacency list, because step 4 must DFS the
//       original trie, not the completed automaton.
//    3. Build T_f (N-1 edges), compute its Euler preorder tin[] and the
//       subtree sizes sz[], so subtree(x) = [tin[x], tin[x]+sz[x]-1].
//    4. Offline DFS over the original trie, maintaining a Fenwick tree on
//       the Euler order of T_f: enter u -> add +1 at tin[u]; answer all
//       queries attached to u by the range sum over subtree(node(x));
//       leave u -> add -1.  The Fenwick tree then contains exactly the
//       nodes of root->u, which is what Lemma 3 needs.
//    5. Print the answers in query order.
//
//  Complexity: O(26*N + (N + M) log N) time, O(26*N + N + M) memory.
//  With N, M <= 1e5 this is about 2.6e6 + 3.4e6 elementary operations;
//  measured well under the 1 s limit (see verify notes).
// ---------------------------------------------------------------------------
//  CORRECTNESS ARGUMENT (summary)
//    (i)   The trie is prefix-closed and contains node(y) for every printed
//          y; the nodes on root->node(y) are exactly the prefixes of y.
//    (ii)  By Lemma 1/2, x is a suffix of a prefix iff that prefix node is
//          in the fail subtree of node(x).
//    (iii) The Fenwick tree at the moment node(y) is entered holds exactly
//          the nodes of root->node(y) (each ancestor added on the way down,
//          each removed on the way up; the DFS visits every node once).
//    (iv)  Hence the reported range sum is exactly the number of ending
//          positions, i.e. the number of occurrences.  All queries are
//          answered at their own y, so all m answers are correct.
// ---------------------------------------------------------------------------
//  EDGE CASES (all exercised by the stress test)
//    * x == y: the node itself is on its own path, so the answer is >= 1
//      (exactly 1 for a single string).
//    * x longer than y: no node of root->y is in subtree(x) -> 0.
//    * the same string printed several times: several print indices map to
//      one trie node; queries are chained by node, so nothing is lost.
//    * 'B' pressed when the slot is empty: the statement promises this does
//      not happen; the code still guards (stays at the root) instead of
//      reading par[root] (which is 0 anyway).
//    * a single letter repeated 1e5 times: the trie is a chain of depth 1e5,
//      so all DFS traversals are iterative (no recursion, no stack overflow).
//    * answers fit in int: at most |y| <= 1e5.
// ---------------------------------------------------------------------------
//  IMPLEMENTATION NOTES
//    * trie[][] is overwritten in place by the goto table; the original
//      edges live in thead/tnxt/tto.
//    * the fail-tree DFS uses a plain stack of node ids; in a preorder the
//      subtree is contiguous, and sz[] was computed by reversing the BFS
//      order (a parent in T_f always appears earlier in the BFS order).
//    * the trie DFS uses an explicit stack with "enter = u, exit = ~u",
//      so no recursion is needed.
//    * fast input via fread, fast output via a manual buffer.
// ---------------------------------------------------------------------------
//  SELF-TEST
//    sample "aPaPBbP / 3 / 1 2 / 1 3 / 2 3" -> "2 / 1 / 0"  (verified)
//    brute-force differential test, negative control, mutation test and
//    ASan/UBSan run at max size: see work/easy/loj2444_verify.md.
// ===========================================================================

#include <cstdio>
#include <cstring>

static const int MAXN = 100005;  // root + at most 1e5 typed letters
static const int MAXM = 100005;  // queries

static int trie[MAXN][26];       // trie, then completed goto table
static int failArr[MAXN];        // AC fail links
static int par[MAXN];            // trie parent

// Original trie adjacency (used by the offline DFS).
static int thead[MAXN], tnxt[MAXN], tto[MAXN], tcnt;

// Fail tree adjacency.
static int fhead[MAXN], fnxt[MAXN], fto[MAXN], fcnt;

// BFS order of trie nodes (root first).
static int orderArr[MAXN], onum;

// Printed strings and queries.
static int nodeOfPrint[MAXN];    // 1-based print index -> trie node
static int headQ[MAXN], qnext[MAXM], qx[MAXM], ansArr[MAXM], qcnt;

// Fail-tree Euler tour and subtree sizes.
static int tinArr[MAXN], toutArr[MAXN], sz[MAXN];

// Fenwick tree over the fail-tree Euler order.
static int bitArr[MAXN + 2], bitN;

// ---------------------------------------------------------------------------
// Fast input
// ---------------------------------------------------------------------------
static char inbuf[1 << 20];
static int inlen = 0, inpos = 0;

static inline int gc() {
    if (inpos == inlen) {
        inlen = (int)fread(inbuf, 1, sizeof(inbuf), stdin);
        inpos = 0;
        if (inlen <= 0) return EOF;
    }
    return (unsigned char)inbuf[inpos++];
}

static int readInt() {
    int c = gc();
    while (c != EOF && (c < '0' || c > '9')) c = gc();
    int x = 0;
    while (c >= '0' && c <= '9') { x = x * 10 + (c - '0'); c = gc(); }
    return x;
}

// ---------------------------------------------------------------------------
// Fenwick tree
// ---------------------------------------------------------------------------
static inline void bitAdd(int i, int v) {
    for (; i <= bitN; i += i & (-i)) bitArr[i] += v;
}
static inline int bitSum(int i) {
    int s = 0;
    for (; i > 0; i -= i & (-i)) s += bitArr[i];
    return s;
}

// ---------------------------------------------------------------------------
// Fast output
// ---------------------------------------------------------------------------
static char outbuf[1 << 20];
static int opos = 0;

static void writeInt(int x) {
    if (x == 0) { outbuf[opos++] = '0'; return; }
    char tmp[16];
    int t = 0;
    while (x > 0) { tmp[t++] = (char)('0' + x % 10); x /= 10; }
    while (t > 0) outbuf[opos++] = tmp[--t];
}

int main() {
    // ---- 1. read operations and build the trie -----------------------------
    char s[MAXN];
    int slen = 0;
    int c = gc();
    while (c != EOF && (c == ' ' || c == '\n' || c == '\r' || c == '\t')) c = gc();
    while (c != EOF && c != ' ' && c != '\n' && c != '\r' && c != '\t') {
        s[slen++] = (char)c;
        c = gc();
    }
    s[slen] = '\0';

    int tot = 0;          // last created node (root is 0)
    int cur = 0;          // current slot position
    int nprint = 0;

    for (int i = 0; i < slen; ++i) {
        char ch = s[i];
        if (ch == 'P') {
            nodeOfPrint[++nprint] = cur;
        } else if (ch == 'B') {
            if (cur != 0) cur = par[cur];   // guard for the invalid case
        } else {
            int cc = ch - 'a';
            int v = trie[cur][cc];
            if (v == 0) {
                v = ++tot;
                trie[cur][cc] = v;
                par[v] = cur;
                // save the ORIGINAL trie edge
                tto[++tcnt] = v;
                tnxt[tcnt] = thead[cur];
                thead[cur] = tcnt;
            }
            cur = v;
        }
    }

    // ---- 2. build fail[] and complete the goto table -----------------------
    // BFS order; parents in the fail tree are always processed earlier.
    int qbuf[MAXN], qh = 0, qt = 0;
    orderArr[onum++] = 0;
    for (int ch = 0; ch < 26; ++ch) {
        int v = trie[0][ch];
        if (v != 0) {
            failArr[v] = 0;
            qbuf[qt++] = v;
            orderArr[onum++] = v;
            fto[++fcnt] = v;
            fnxt[fcnt] = fhead[0];
            fhead[0] = fcnt;
        }
    }
    while (qh < qt) {
        int u = qbuf[qh++];
        for (int ch = 0; ch < 26; ++ch) {
            int v = trie[u][ch];
            if (v != 0) {
                failArr[v] = trie[failArr[u]][ch];  // already completed row
                qbuf[qt++] = v;
                orderArr[onum++] = v;
                fto[++fcnt] = v;
                fnxt[fcnt] = fhead[failArr[v]];
                fhead[failArr[v]] = fcnt;
            } else {
                trie[u][ch] = trie[failArr[u]][ch];
            }
        }
    }

    // ---- 3. fail-tree subtree sizes and Euler preorder ---------------------
    for (int i = 0; i <= tot; ++i) sz[i] = 1;
    for (int i = onum - 1; i >= 1; --i) {
        int u = orderArr[i];
        sz[failArr[u]] += sz[u];
    }

    static int stk[MAXN];
    int top = 0, timer = 0;
    stk[top++] = 0;
    while (top > 0) {
        int u = stk[--top];
        tinArr[u] = ++timer;
        for (int e = fhead[u]; e != 0; e = fnxt[e]) stk[top++] = fto[e];
    }
    for (int u = 0; u <= tot; ++u) toutArr[u] = tinArr[u] + sz[u] - 1;
    bitN = timer;

    // ---- 4. read queries, chain them by the trie node of y -----------------
    int m = readInt();
    for (int i = 1; i <= m; ++i) {
        int x = readInt();
        int y = readInt();
        ++qcnt;                      // query order == output order
        qx[qcnt] = nodeOfPrint[x];
        qnext[qcnt] = headQ[nodeOfPrint[y]];
        headQ[nodeOfPrint[y]] = qcnt;
        ansArr[qcnt] = 0;
    }

    // ---- 5. offline DFS over the ORIGINAL trie -----------------------------
    static int st2[2 * MAXN];
    int top2 = 0;
    st2[top2++] = 0;
    while (top2 > 0) {
        int code = st2[--top2];
        if (code >= 0) {
            int u = code;
            bitAdd(tinArr[u], 1);
            for (int q = headQ[u]; q != 0; q = qnext[q]) {
                int x = qx[q];
                ansArr[q] = bitSum(toutArr[x]) - bitSum(tinArr[x] - 1);
            }
            st2[top2++] = ~u;        // exit marker
            for (int e = thead[u]; e != 0; e = tnxt[e]) st2[top2++] = tto[e];
        } else {
            int u = ~code;
            bitAdd(tinArr[u], -1);
        }
    }

    // ---- 6. output ---------------------------------------------------------
    for (int i = 1; i <= m; ++i) {
        writeInt(ansArr[i]);
        outbuf[opos++] = '\n';
        if (opos > (1 << 20) - 32) {
            fwrite(outbuf, 1, opos, stdout);
            opos = 0;
        }
    }
    if (opos > 0) fwrite(outbuf, 1, opos, stdout);
    return 0;
}
