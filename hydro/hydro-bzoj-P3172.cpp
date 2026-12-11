// BZOJ 3172 / [TJOI2013] Ci Dun (word) -- count occurrences of every word
// among all N input words (overlapping occurrences inside each word count).
//
// Idea: put every word into an Aho-Corasick trie.  While inserting a word we
// walk the very same trie path the automaton would walk, so occ[node]++ on
// that path counts how many times the node's string occurs as a prefix of an
// input word, at a concrete position.  Every occurrence of a trie string S is
// an occurrence of a fail-ancestor of the state reached at that position, so
// summing occ over the fail subtree (reverse BFS order) gives the number of
// occurrences of S in the whole corpus.  Answer of word i = occ[terminal[i]].
//
// Complexity: O(total_len * 26) time, O(total_len * 26) ints memory.
#include <cstdio>
#include <cstring>

const int MAXLEN = 1000005;   // total length <= 1e6, so nodes <= 1e6 + 1
const int MAXW = 205;
const int ALPHA = 26;

static int nxt[MAXLEN][ALPHA];  // trie children, later turned into full DFA
static int fail[MAXLEN];
static int occ[MAXLEN];
static int que[MAXLEN];
static int term[MAXW];
static char buf[MAXLEN];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;

    int tot = 0;                       // number of allocated nodes, root is 0
    memset(nxt[0], 0, sizeof(nxt[0]));
    for (int i = 1; i <= n; ++i) {
        if (scanf("%s", buf) != 1) buf[0] = '\0';
        int u = 0;
        for (const char *p = buf; *p; ++p) {
            int c = *p - 'a';
            if (c < 0 || c >= ALPHA) continue;      // defensive, input is a-z
            if (!nxt[u][c]) {
                ++tot;
                memset(nxt[tot], 0, sizeof(nxt[tot]));
                nxt[u][c] = tot;
            }
            u = nxt[u][c];
            ++occ[u];
        }
        term[i] = u;
    }

    // Build fail links and complete the DFA in BFS order.
    int head = 0, tail = 0;
    for (int c = 0; c < ALPHA; ++c) {
        int v = nxt[0][c];
        if (v) {
            fail[v] = 0;
            que[tail++] = v;
        } else {
            nxt[0][c] = 0;
        }
    }
    while (head < tail) {
        int u = que[head++];
        for (int c = 0; c < ALPHA; ++c) {
            int v = nxt[u][c];
            if (v) {
                fail[v] = nxt[fail[u]][c];
                que[tail++] = v;
            } else {
                nxt[u][c] = nxt[fail[u]][c];
            }
        }
    }

    // Reverse BFS order: push each node's count to its fail father.
    for (int i = tail - 1; i >= 0; --i) {
        int u = que[i];
        occ[fail[u]] += occ[u];
    }

    for (int i = 1; i <= n; ++i) printf("%d\n", occ[term[i]]);
    return 0;
}
