// Hydro bzoj-P4516  [SDOI2016] "sheng cheng mo zhou" (generating magic spells)
// n <= 100000, magic characters are integers in [1, 1e9]  (huge alphabet, ties common)
// For every prefix S[1..i] print the number of distinct non-empty substrings of it.
//
// Algorithm: suffix automaton built incrementally.
//   Claim: #distinct substrings of S == sum over states v of ( len[v] - len[link[v]] ).
//   Proof: every state v is the set of end positions of a class of substrings; the
//   substrings of that class have lengths len[link[v]]+1 .. len[v], one per length,
//   and each distinct substring belongs to exactly one class.  Starting from the
//   initial state 0 with len=0, link=-1, the sum is 0, so the classes partition all
//   distinct substrings and the formula counts them.
//   Appending one character creates exactly one new state `cur` (plus at most one
//   clone), so only cur's term changes:
//        ans += len[cur] - len[link[cur]].
//   When a clone is created, len[clone] = len[p]+1 and both link[q] and link[cur]
//   become clone, so (len[q]-len[clone]) + (len[cur]-len[clone]) keeps the old total
//   of q plus the new class of cur -> the single increment above stays exact.
//   The answer can reach n(n+1)/2 ~ 5e9, hence a 64-bit accumulator.
//
// Large alphabet: transitions are stored in ONE flat hash map keyed by
// (state << 32) | character, plus one small per-state list of outgoing characters
// used to copy a state's transitions when it is cloned.  A [state][sigma] matrix is
// impossible here (sigma = 1e9) and a linked list of edges would degrade to O(n)
// per lookup when state 0 owns n distinct characters.
//
// Complexity: O(n) expected time (hash lookups, amortised cloning), O(n) memory:
// at most 2n-1 states and 3n-4 transitions.  Sizes are taken from the input n.
#include <cstdio>
#include <vector>
#include <unordered_map>

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    if (n <= 0) return 0;

    const size_t cap = 2 * (size_t)n + 5;          // max states = 2n-1
    std::vector<int> link(cap, -1);
    std::vector<int> len(cap, 0);
    std::vector<std::vector<int> > out(cap);       // outgoing characters per state

    std::unordered_map<long long, int> tr;
    tr.reserve((size_t)(4 * n + 16));
    tr.max_load_factor(0.7f);

    int sz = 1, last = 0;
    link[0] = -1;
    long long ans = 0;

    for (int i = 0; i < n; ++i) {
        int x;
        if (scanf("%d", &x) != 1) return 0;
        const long long c = (long long)(unsigned int)x;   // x >= 1, fits in 32 bits

        const int cur = sz++;
        len[cur] = len[last] + 1;

        int p = last;
        while (p != -1 && tr.find(((long long)p << 32) | c) == tr.end()) {
            tr[((long long)p << 32) | c] = cur;
            out[p].push_back(x);
            p = link[p];
        }
        if (p == -1) {
            link[cur] = 0;                    // character never seen: attach to initial state
        } else {
            const int q = tr[((long long)p << 32) | c];
            if (len[p] + 1 == len[q]) {
                link[cur] = q;                // q already splits at the right length
            } else {
                const int clone = sz++;
                len[clone] = len[p] + 1;
                link[clone] = link[q];
                out[clone] = out[q];          // same outgoing characters as q
                for (size_t k = 0; k < out[q].size(); ++k) {
                    const long long cc = (long long)(unsigned int)out[q][k];
                    tr[((long long)clone << 32) | cc] = tr[((long long)q << 32) | cc];
                }
                while (p != -1) {
                    std::unordered_map<long long, int>::iterator it =
                        tr.find(((long long)p << 32) | c);
                    if (it == tr.end() || it->second != q) break;
                    it->second = clone;       // redirect transitions that pointed at q
                    p = link[p];
                }
                link[q] = clone;
                link[cur] = clone;
            }
        }
        last = cur;
        ans += (long long)len[cur] - len[link[cur]];
        printf("%lld\n", ans);
    }
    return 0;
}
