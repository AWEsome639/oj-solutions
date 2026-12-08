// LibreOJ #10061  "Shortest master string"  (original: HNOI 2006)
// Display id = API id = 10061 (verified: getProblem meta.id == meta.displayId).
// Standard IO, 1000 ms, 512 MiB, no special judge (answer is a string, unique
// because of the lexicographic tie-break), no file IO.
//
// Problem restated:
//   Given n <= 12 non-empty strings S_i over 'A'..'Z', |S_i| <= 50, find the
//   shortest string T that contains every S_i as a substring; among all
//   shortest ones output the lexicographically smallest.
//
// Algorithm: Aho-Corasick automaton + BFS over states (trie node, match mask).
//   Every state is (v, m): v = the longest suffix of the text read so far that
//   is a trie prefix, m = bitmask of patterns already seen as substrings.
//   Reading one letter c moves to (go[v][c], m | out[go[v][c]]).
//   BFS from (root, 0); the first time a state with m == full is reached we
//   have the shortest answer.
//
// Why the first hit is also the lexicographically smallest shortest string:
//   1) All edges have weight 1, so BFS layer d <-> strings of length d.
//   2) Invariant: when a layer is queued, its states are ordered by the
//      lexicographic order of the strings stored for them.  Base layer 1 is
//      produced by expanding the root over 'A'..'Z' in that order.  Step: if
//      the previous layer is in lex order, expanding states in queue order and
//      each state over 'A'..'Z' produces next-layer strings in lex order
//      (equal-length prefixes: p < q implies p+c < q+d for any letters c,d).
//      So layer d is queued in lex order.
//   3) First visit wins: a state reached earlier has a strictly shorter string;
//      a state reached at the same layer keeps the lexicographically smaller
//      string.  Both facts are safe to prune, because the set of patterns that
//      can still be completed depends only on the state (v, m), not on the
//      text that reached it, and an extra prefix letter is never needed.
//   Therefore the first discovered full-mask state corresponds to the
//   lexicographically smallest string among all shortest ones.
//
// Proof of the state semantics (why mask is correct):
//   out[v] is initialized with the patterns ending exactly at v, and while
//   building fail links we do out[v] |= out[fail[v]].  By induction on depth,
//   out[v] is exactly the set of patterns that are suffixes of v's label, so
//   appending c to the text can only add the patterns in out[go[v][c]]; the
//   mask therefore grows exactly by the newly finished patterns.
//
// Complexity: at most 1 + 12*50 = 601 trie nodes and 2^12 = 4096 masks,
//   so <= 601*4096 = 2,461,696 states and <= 26 transitions each:
//   O(nodes * 2^n * 26) time (~6.4e7 simple steps in the worst case),
//   O(nodes * 2^n) memory (~12 MB of ints + 2.4 MB of chars).
//   The answer length is at most sum |S_i| <= 600 (concatenation is valid),
//   so the reconstruction buffer is 16*50+8 bytes.
//
// No shifting by a variable amount >= 32 is used: the mask shift is the
// compile-time constant 12 (n <= 12).  No silent clamping anywhere.

#include <cstdio>
#include <cstring>
#include <vector>

using namespace std;

static const int MAX_NODES = 12 * 50 + 5;  // <= 601
static const int ALPHA = 26;
static const int MASK_SHIFT = 12;          // n <= 12
static const int MAX_ANSWER = 12 * 50 + 8;

static int go[MAX_NODES][ALPHA];
static int failLink[MAX_NODES];
static int outMask[MAX_NODES];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;

    memset(go, -1, sizeof(go));
    memset(failLink, 0, sizeof(failLink));
    memset(outMask, 0, sizeof(outMask));

    int nodes = 1;
    char buf[64];
    for (int i = 0; i < n; ++i) {
        if (scanf("%63s", buf) != 1) return 0;
        int v = 0;
        for (const char *p = buf; *p != 0; ++p) {
            int c = *p - 'A';
            if (go[v][c] == -1) {
                memset(go[nodes], -1, sizeof(go[nodes]));
                go[v][c] = nodes;
                ++nodes;
            }
            v = go[v][c];
        }
        outMask[v] |= 1 << i;
    }

    // Build failure links and complete the transition table.
    static int que[MAX_NODES];
    int head = 0, tail = 0;
    for (int c = 0; c < ALPHA; ++c) {
        if (go[0][c] == -1) {
            go[0][c] = 0;
        } else {
            failLink[go[0][c]] = 0;
            que[tail++] = go[0][c];
        }
    }
    while (head < tail) {
        int u = que[head++];
        outMask[u] |= outMask[failLink[u]];
        for (int c = 0; c < ALPHA; ++c) {
            int v = go[u][c];
            if (v == -1) {
                go[u][c] = go[failLink[u]][c];
            } else {
                failLink[v] = go[failLink[u]][c];
                que[tail++] = v;
            }
        }
    }

    const int fullMask = (1 << n) - 1;
    const int maskAll = (1 << MASK_SHIFT) - 1;
    const int totalStates = nodes << MASK_SHIFT;

    // par[s] == -2  <=>  state s not visited yet; par[rootState] == -1.
    vector<int> par((size_t)totalStates, -2);
    vector<unsigned char> pch((size_t)totalStates, 0);
    vector<int> stateQue((size_t)totalStates);

    int qh = 0, qt = 0;
    par[0] = -1;
    stateQue[qt++] = 0;

    int foundState = -1;
    while (qh < qt && foundState < 0) {
        int s = stateQue[qh++];
        int v = s >> MASK_SHIFT;
        int mask = s & maskAll;
        for (int c = 0; c < ALPHA; ++c) {
            int v2 = go[v][c];
            int m2 = mask | outMask[v2];
            int s2 = (v2 << MASK_SHIFT) | m2;
            if (par[s2] != -2) continue;
            par[s2] = s;
            pch[s2] = (unsigned char)c;
            if (m2 == fullMask) {
                foundState = s2;
                break;
            }
            stateQue[qt++] = s2;
        }
    }

    // A solution always exists (concatenate all S_i), so foundState >= 0.
    char answer[MAX_ANSWER];
    int len = 0;
    int s = foundState;
    while (par[s] != -1) {
        answer[len++] = (char)('A' + (int)pch[s]);
        s = par[s];
    }
    for (int i = len - 1; i >= 0; --i) putchar(answer[i]);
    putchar('\n');
    return 0;
}
