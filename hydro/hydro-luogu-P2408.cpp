// hydro luogu-P2408 "number of distinct substrings"
//   input : n, then a string of n lowercase letters (n <= 1e5)
//   output: how many different substrings it has (64-bit)
//
// DERIVATION
// ----------
// Brute force enumerates O(n^2) substrings and dedups them with a set: O(n^3)
// character work.  We need O(n).  The suffix automaton (SAM) does the counting
// without ever listing a substring.
//
// STEP 1.  What the SAM is.
//   The SAM of s is the smallest DFA (deterministic, so it has at most one
//   transition per (state, character)) that accepts exactly the set of suffixes
//   of s.  Equivalently: reading s from the root, every path spells a substring
//   of s, and every substring of s is spelled by some path from the root.
//
// STEP 2.  Why counting paths is wrong.
//   The automaton is deterministic over positions, not over strings: two
//   different paths can spell the same string (e.g. for s = "aa" the paths
//   root-a->1 and root-a->2 both spell "a").  So "number of paths" overcounts.
//
// STEP 3.  States partition the substrings.
//   Define endpos(t) = the set of end positions of occurrences of t in s.  Two
//   substrings are in the same SAM state exactly when their endpos sets are
//   equal; this is an equivalence relation, so the states partition all
//   non-empty substrings into classes.  For a state v let len[v] be the length
//   of the longest string in its class.  Members of the class are exactly the
//   suffixes of that longest string with lengths (len[link[v]], len[v]]:
//     - len[link[v]] is the longest length already belonging to the parent
//       class, and
//     - making the current string shorter than or equal to len[link[v]] puts
//       it in a strictly larger endpos set, i.e. a different class.
//   Hence state v owns exactly  len[v] - len[link[v]]  distinct substrings.
//
// STEP 4.  Answer.
//   The classes are disjoint and cover every non-empty substring, so
//     answer = sum over v != root of (len[v] - len[link[v]]).
//   The root stands for the empty string; it contributes 0 because we start the
//   sum at the second state.
//
// COMPLEXITY
//   O(n) transitions in total (amortised; the two while loops sum to O(n)),
//   states <= 2n-1, memory O(26 * states) ints.  The answer is at most
//   n(n+1)/2 = 5'000'050'000 for n = 1e5, which does not fit in 32 bits, so the
//   accumulator is long long and the answer is printed with %lld.
//
// Implementation notes: the alphabet is compressed to the distinct characters
// that actually occur (the statement promises lowercase letters, so at most 26),
// which keeps the transition table exactly as small as needed.

#include <cstdio>
#include <cstring>
#include <vector>

using namespace std;

int main() {
    int n = 0;
    if (scanf("%d", &n) != 1) return 0;   // n is only used as a hint; the real
                                          // length comes from the string itself
    static char s[200005];
    if (scanf("%s", s) != 1) {            // no characters at all: no substrings
        printf("0\n");
        return 0;
    }
    int m = (int)strlen(s);

    // Compress the alphabet by order of first appearance; A = alphabet size.
    int id[256];
    memset(id, -1, sizeof(id));
    int A = 0;
    for (int i = 0; i < m; i++) {
        unsigned char ch = (unsigned char)s[i];
        if (id[ch] < 0) id[ch] = A++;
    }

    int maxSt = 2 * m + 5;                        // SAM has at most 2m-1 states
    vector<int> len(maxSt, 0);                    // longest string length
    vector<int> link(maxSt, -1);                  // suffix link
    vector<int> tr((size_t)maxSt * A, -1);        // transition table
    int sz = 1, last = 0;                         // state 0 is the root
    link[0] = -1;                                 // no suffix link out of root

    for (int i = 0; i < m; i++) {
        int c = id[(unsigned char)s[i]];
        int cur = sz++;
        len[cur] = len[last] + 1;                 // cur owns at least s[..i]
        int p = last;
        // Add transitions to cur along the suffix-link chain of last.
        while (p != -1 && tr[(size_t)p * A + c] == -1) {
            tr[(size_t)p * A + c] = cur;
            p = link[p];
        }
        if (p == -1) {
            link[cur] = 0;                        // no previous occurrence: root
        } else {
            int q = tr[(size_t)p * A + c];
            if (len[p] + 1 == len[q]) {
                link[cur] = q;                    // q already starts one longer
            } else {
                // q is too long for the new context: split it with a clone,
                // which copies q's transitions and takes over the states that
                // must now be reachable one character earlier.
                int clone = sz++;
                len[clone] = len[p] + 1;
                memcpy(&tr[(size_t)clone * A], &tr[(size_t)q * A],
                       sizeof(int) * (size_t)A);
                link[clone] = link[q];
                while (p != -1 && tr[(size_t)p * A + c] == q) {
                    tr[(size_t)p * A + c] = clone;
                    p = link[p];
                }
                link[q] = clone;
                link[cur] = clone;
            }
        }
        last = cur;
    }

    long long ans = 0;
    for (int v = 1; v < sz; v++) ans += (long long)len[v] - len[link[v]];
    printf("%lld\n", ans);
    return 0;
}
