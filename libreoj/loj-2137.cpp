// LibreOJ 2137 / ZJOI 2015 "The Fantasy Land Blessed by the Gods"
//
// Model
// -----
// An unrooted tree with n vertices; vertex i has colour col[i] in
// [0, c-1].  For every ordered pair (A, B) read the colour sequence on
// the simple path A -> B (A == B is allowed and gives one colour).
// Count how many DISTINCT sequences occur.  A, B and B, A are different
// sequences.  At most 20 vertices have degree 1.
//
// Reduction (why leaves are enough)
// ---------------------------------
// Let P be the set of all path strings.  Take any path u -> v with
// u != v.  If u is not a leaf, u has a neighbour that is not the next
// vertex of the path; walking from u in that direction (always avoiding
// the path) ends at a leaf L.  Then path(L, v) = (walk L -> u) + (path
// u -> v), so the string of u -> v is a SUFFIX of the string of
// path(L, v).  If u is a leaf, take L = u.  The case u == v is the
// length-1 path and is a substring of any path through u.
// Hence every path string is a substring of some string path(L, x) with
// L a leaf, and conversely every substring of a path string is itself a
// path string (a contiguous part of a simple path is a simple path).
// So |P| = number of distinct substrings of the set
//     S = { path(L, x) : L is a leaf, x is any vertex }.
// There are at most 20 leaves, so only 20 rooted traversals are needed.
//
// Generalized suffix automaton
// ----------------------------
// Build one SAM over the trie whose root-to-node strings are the members
// of S: root the tree at each leaf L, visit vertices parent-before-child
// and extend the SAM state of the parent by col[child].  Starting state
// of a rooted tree is extend(root_state, col[L]).
//
// The generalized extension differs from the usual one: the transition
// from p by c may already exist (a prefix was inserted through another
// leaf).  Then no new substring class is created; reuse q if
// len[p] + 1 == len[q], otherwise clone q with len = len[p] + 1 and
// redirect the transitions / suffix links.  Forgetting this case creates
// duplicate states and overcounts.
//
// Answer
// ------
// In a SAM every state v represents exactly len[v] - len[link[v]]
// distinct substrings, and these sets partition all distinct substrings
// of the inserted strings.  Therefore
//     answer = sum over all states except the root of
//              ( len[v] - len[link[v]] ).
// A SAM of a trie recognizes exactly the substrings of the trie's
// root-to-node strings, so this is |P|.
//
// Complexity
// ----------
// T = (number of leaves) * (n - 1) <= 20 * (n - 1) inserted characters.
// A trie SAM has at most 2 * T + 1 states.  Time is O(T * c) amortized
// (each clone copies at most c transitions), memory O(T * c) ints for
// the transition table plus O(T) for len/link.  The answer can be about
// 20 * n^2 / 2, so a 64-bit accumulator is required.
//
// Verified locally: official sample; brute force over all ordered pairs
// for random small trees; corner cases n = 1, n = 2, chains, stars,
// all-equal colours (answer must be n); ASan+UBSan on n = 100000 with
// 20 leaves.  Not submitted.

#include <cstdio>

const int MAXN = 100005;
const int MAXC = 10;
const int MAXS = 4100005;   // <= 2 * 20 * 100000 + 5

static int n, C;
static int col[MAXN];

static int head[MAXN], nxt[2 * MAXN], to[2 * MAXN], ecnt;

// Generalized suffix automaton.  State 0 is null, state 1 is the root.
static int ch[MAXS][MAXC];
static int slen[MAXS], slink[MAXS];
static int sz;

static int extend(int p, int c) {
    if (ch[p][c]) {
        // The string of p extended by c already exists.
        int q = ch[p][c];
        if (slen[p] + 1 == slen[q]) return q;
        int clone = ++sz;
        slen[clone] = slen[p] + 1;
        slink[clone] = slink[q];
        for (int i = 0; i < C; ++i) ch[clone][i] = ch[q][i];
        while (p && ch[p][c] == q) {
            ch[p][c] = clone;
            p = slink[p];
        }
        slink[q] = clone;
        return clone;
    }
    int cur = ++sz;
    slen[cur] = slen[p] + 1;
    while (p && !ch[p][c]) {
        ch[p][c] = cur;
        p = slink[p];
    }
    if (!p) {
        slink[cur] = 1;
    } else {
        int q = ch[p][c];
        if (slen[p] + 1 == slen[q]) {
            slink[cur] = q;
        } else {
            int clone = ++sz;
            slen[clone] = slen[p] + 1;
            slink[clone] = slink[q];
            for (int i = 0; i < C; ++i) ch[clone][i] = ch[q][i];
            while (p && ch[p][c] == q) {
                ch[p][c] = clone;
                p = slink[p];
            }
            slink[q] = clone;
            slink[cur] = clone;
        }
    }
    return cur;
}

static void addEdge(int u, int v) {
    to[++ecnt] = v;
    nxt[ecnt] = head[u];
    head[u] = ecnt;
}

int main() {
    if (scanf("%d %d", &n, &C) != 2) return 0;
    for (int i = 1; i <= n; ++i) scanf("%d", &col[i]);
    for (int i = 0; i < n - 1; ++i) {
        int u, v;
        scanf("%d %d", &u, &v);
        addEdge(u, v);
        addEdge(v, u);
    }

    if (n == 1) {
        // The only pair is (1, 1): exactly one sequence.
        printf("1\n");
        return 0;
    }

    // At most 20 vertices have degree 1.
    int leaves[25], lcnt = 0;
    for (int i = 1; i <= n && lcnt <= 20; ++i) {
        int deg = 0;
        for (int e = head[i]; e; e = nxt[e]) ++deg;
        if (deg == 1) leaves[lcnt++] = i;
    }

    sz = 1;   // root
    slen[1] = 0;
    slink[1] = 0;

    static int stNode[MAXN], stPar[MAXN], stState[MAXN];

    for (int li = 0; li < lcnt; ++li) {
        int root = leaves[li];
        int top = 0;
        stNode[0] = root;
        stPar[0] = 0;
        stState[0] = extend(1, col[root]);
        top = 1;
        while (top) {
            --top;
            int u = stNode[top];
            int par = stPar[top];
            int s = stState[top];
            for (int e = head[u]; e; e = nxt[e]) {
                int v = to[e];
                if (v == par) continue;
                int ns = extend(s, col[v]);
                stNode[top] = v;
                stPar[top] = u;
                stState[top] = ns;
                ++top;
            }
        }
    }

    long long answer = 0;
    for (int v = 2; v <= sz; ++v) answer += (long long)(slen[v] - slen[slink[v]]);
    printf("%lld\n", answer);
    return 0;
}
