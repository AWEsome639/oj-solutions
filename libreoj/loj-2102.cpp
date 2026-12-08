// LibreOJ #2102 "String Theory" (TJOI2015)
// displayId 2102, API problemId 2102, 1000 ms, 256 MiB, checker = lines,
// no subtasks. Statistics (2026-12-07): AC 1116 / SUB 3232 (34.53%).
// This account has zero submissions on this problem:
//   querySubmission(problemId=2102, submitter="Andrew_Oscar") -> [].
//
// Task: k-th smallest substring of S (n <= 5e5, K <= 1e9).
//   T=0: equal substrings at different positions count as one string.
//   T=1: every occurrence counts separately.
//
// Suffix automaton (SAM) facts used:
//   * every distinct substring corresponds to exactly one path from the
//     initial state, and conversely every path spells a substring;
//   * if state v is reached by substring s, then |endpos(s)| = sz[v], where
//     sz[v] is the number of terminal prefixes in v's suffix-link subtree
//     (a prefix state starts with 1, clones with 0, then sum children);
//   * let g[v] be the total weight of non-empty paths starting at v:
//         g[v] = sum over transitions v->u of (sz[u] + g[u]).
//     Here sz[u] is the weight of the one-letter string ending at u, and
//     g[u] covers all strictly longer strings with that prefix. Every
//     transition satisfies len[u] > len[v], so the graph is a DAG and g can
//     be evaluated by decreasing len (no recursion, constant stack).
//   * T=0: set every sz[v] = 1 before computing g, so each path (each
//     distinct substring) contributes exactly 1.
//     T=1: keep real endpos sizes, so a path ending at u contributes sz[u].
//   * Lexicographic walk from the initial state, transitions in 'a'..'z'
//     order: the block for character c is sz[u] + g[u] strings, whose first
//     sz[u] entries are the string itself (all its occurrences) and whose
//     remaining g[u] entries are the longer strings starting with it, in
//     lexicographic order by induction. Subtract whole blocks while K is
//     larger than the block, then descend; stop when K falls in the first
//     sz[u] entries of the chosen block.
//   * If K > g[initial], fewer than K substrings exist, print -1.
//
// Complexity: time O(26 n) (SAM construction is amortized O(n); the DP and
// the walk scan 26 transitions per state), memory O(26 n) ints.

#include <cstdio>
#include <cstring>

static const int MAXN = 500000 + 5;
static const int MAXS = 2 * MAXN;

static char s[MAXN];
static int nxt[MAXS][26];
static int linkv[MAXS];
static int lenv[MAXS];
static long long sz[MAXS];
static long long g[MAXS];
static int bucket[MAXN];
static int order[MAXS];

int main() {
    if (scanf("%s", s) != 1) return 0;
    int T;
    long long K;
    if (scanf("%d %lld", &T, &K) != 2) return 0;
    int n = (int)strlen(s);

    memset(nxt, -1, sizeof(nxt));
    linkv[0] = -1;
    lenv[0] = 0;
    sz[0] = 0;
    int last = 0, tot = 0;

    for (int i = 0; i < n; i++) {
        int c = s[i] - 'a';
        int cur = ++tot;
        lenv[cur] = lenv[last] + 1;
        sz[cur] = 1;
        int p = last;
        while (p != -1 && nxt[p][c] == -1) {
            nxt[p][c] = cur;
            p = linkv[p];
        }
        if (p == -1) {
            linkv[cur] = 0;
        } else {
            int q = nxt[p][c];
            if (lenv[p] + 1 == lenv[q]) {
                linkv[cur] = q;
            } else {
                int clone = ++tot;
                lenv[clone] = lenv[p] + 1;
                linkv[clone] = linkv[q];
                sz[clone] = 0;
                memcpy(nxt[clone], nxt[q], sizeof(nxt[q]));
                while (p != -1 && nxt[p][c] == q) {
                    nxt[p][c] = clone;
                    p = linkv[p];
                }
                linkv[q] = clone;
                linkv[cur] = clone;
            }
        }
        last = cur;
    }

    int maxlen = lenv[last];
    memset(bucket, 0, sizeof(int) * (maxlen + 1));
    for (int i = 0; i <= tot; i++) bucket[lenv[i]]++;
    for (int i = 1; i <= maxlen; i++) bucket[i] += bucket[i - 1];
    for (int i = tot; i >= 0; i--) order[--bucket[lenv[i]]] = i;

    for (int i = tot; i >= 1; i--) {
        int v = order[i];
        if (linkv[v] >= 0) sz[linkv[v]] += sz[v];
    }

    if (T == 0) {
        for (int v = 0; v <= tot; v++) sz[v] = 1;
    }

    for (int i = tot; i >= 0; i--) {
        int v = order[i];
        long long acc = 0;
        for (int c = 0; c < 26; c++) {
            int u = nxt[v][c];
            if (u >= 0) acc += sz[u] + g[u];
        }
        g[v] = acc;
    }

    if (K > g[0]) {
        printf("-1\n");
        return 0;
    }

    int v = 0;
    while (1) {
        for (int c = 0; c < 26; c++) {
            int u = nxt[v][c];
            if (u < 0) continue;
            long long block = sz[u] + g[u];
            if (K > block) {
                K -= block;
                continue;
            }
            putchar('a' + c);
            if (K <= sz[u]) {
                putchar('\n');
                return 0;
            }
            K -= sz[u];
            v = u;
            break;
        }
    }
}
