/* [HNOI2004] L language   Hydro pid 6334 / luogu P2292
 *
 * Input : n words (dictionary, n<=20, |s|<=20), m articles
 *         (m<=50, |t|<=2e6 each), all lowercase letters.
 * Output: for every article, the length of the longest prefix that can
 *         be split completely into dictionary words (0 if none).
 *
 * dp[j] = 1 iff t[1..j] is splittable; dp[0] = 1.
 *   dp[j] = OR_{w in D, w == t[j-|w|+1..j]} dp[j-|w|].
 *
 * AC automaton view: after reading t[1..j] the state q is the longest
 * suffix of t[1..j] that is a trie prefix.  Every dictionary word that
 * ends at position j is a terminal node on q's fail chain (q included).
 * For a state u let mk[u] be a bit mask: bit (L-1) is set iff some
 * dictionary word of length L ends at u's position.  BFS fixes
 * fail[] in increasing depth order, so mk[u] |= mk[fail[u]] makes
 * mk[u] describe the whole fail chain.
 *
 * Keep the last 20 dp values in one 20-bit word W, bit (L-1) = dp[j-L].
 * Then dp[j] = (W & mk[q]) != 0, and
 *     W <- ((W << 1) | dp[j]) & 0xFFFFF.
 * Total work is O(total input length) with a tiny constant; |s|<=20 is
 * what makes the 20-bit window enough.
 */
#include <cstdio>
#include <cstring>

static const int MAXNODE = 512;          /* 1 + 20*20 trie nodes */
static const int ALPHA = 26;
static char word[32];
static char text[2000005];

int nxt[MAXNODE][ALPHA];
int fail_[MAXNODE];
int mk[MAXNODE];
int qbuf[MAXNODE];

int main(void) {
    int n, m;
    if (scanf("%d%d", &n, &m) != 2) return 0;

    int nodes = 1;
    memset(nxt, 0, sizeof(nxt));
    memset(mk, 0, sizeof(mk));

    for (int i = 0; i < n; ++i) {
        scanf("%30s", word);
        int u = 0, len = 0;
        for (const char *p = word; *p; ++p, ++len) {
            int c = *p - 'a';
            if (!nxt[u][c]) nxt[u][c] = nodes++;
            u = nxt[u][c];
        }
        mk[u] |= 1 << (len - 1);          /* word of length len ends here */
    }

    /* Build the trie graph: complete goto table + fail links. */
    int head = 0, tail = 0;
    fail_[0] = 0;
    for (int c = 0; c < ALPHA; ++c) {
        if (nxt[0][c]) {
            int v = nxt[0][c];
            fail_[v] = 0;
            qbuf[tail++] = v;
        }
    }
    while (head < tail) {
        int u = qbuf[head++];
        mk[u] |= mk[fail_[u]];            /* inherit shorter suffixes */
        for (int c = 0; c < ALPHA; ++c) {
            int v = nxt[u][c];
            if (v) {
                fail_[v] = nxt[fail_[u]][c];
                qbuf[tail++] = v;
            } else {
                nxt[u][c] = nxt[fail_[u]][c];
            }
        }
    }

    for (int qi = 0; qi < m; ++qi) {
        scanf("%2000000s", text);
        int q = 0, ans = 0;
        unsigned int W = 1u;              /* bit0 = dp[0] = 1 */
        for (int j = 0; text[j]; ++j) {
            q = nxt[q][text[j] - 'a'];
            unsigned int d = (W & (unsigned int)mk[q]) ? 1u : 0u;
            if (d) ans = j + 1;
            W = ((W << 1) | d) & 0xFFFFFu; /* keep dp[j-19..j] */
        }
        printf("%d\n", ans);
    }
    return 0;
}
