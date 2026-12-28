#include <bits/stdc++.h>

using namespace std;

/*
 * MORPH - Morphing is Fun
 *
 * Let phi(c) be the rule word of color c and W_t = phi^t('a').
 * Watching a fixed prefix works iff W_t does NOT converge pointwise;
 * the required answer is YES iff W_t converges (every position eventually
 * stops changing colors).
 *
 * 1) A letter c is "finite" iff phi^i(c) eventually becomes a fixed finite
 *    word, i.e. phi^{i+1}(c) = phi^i(c) for some i.
 *    In the dependency graph (u -> every letter occurring in phi(u)), c is
 *    finite iff every cycle reachable from c is a trivial self-loop r -> r
 *    with phi(r) = r.  Any other reachable cycle (length > 1, or containing
 *    a vertex whose rule has length >= 2) makes c non-finite.
 *
 * 2) For a non-finite letter d, phi(d) contains at least one non-finite
 *    letter.  Let next(d) be the first non-finite letter occurring in phi(d),
 *    and let hasFinitePrefix(d) be true iff the first character of phi(d)
 *    is finite.
 *
 * 3) Starting from 'a':
 *      - if 'a' is finite, W_t converges;
 *      - otherwise follow next() until a cycle is found.
 *        * cycle length 1: converges (phi(d) starts with d, or a non-empty
 *          stabilized finite prefix accumulates before d);
 *        * cycle length > 1: converges iff at least one vertex on the cycle
 *          has a finite first letter in its rule.  If all cycle vertices
 *          start with a non-finite letter, the first letter cycles forever
 *          and W_t diverges.
 *
 * Complexity per test case: O(n^3 / word_size + total rule length), n <= 26.
 * No big-length simulation is performed, so exponential word growth cannot
 * overflow any built-in type; bitmasks use 64-bit unsigned integers.
 */

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;  // check EOF / empty input

    string output;
    if (t > 0) output.reserve(static_cast<size_t>(t) * 4);

    while (t-- > 0) {
        int n;
        if (!(cin >> n)) break;  // defensive EOF check for malformed input
        if (n < 1 || n > 26) return 0;  // outside stated constraints

        vector<string> rule(n);
        for (int i = 0; i < n; ++i) {
            if (!(cin >> rule[i])) return 0;
        }

        // reach[u]: bitmask of letters reachable from u by >= 1 dependency edge.
        uint64_t reach[26] = {};
        for (int u = 0; u < n; ++u) {
            for (char ch : rule[u]) {
                int v = ch - 'a';
                if (v >= 0 && v < 26) reach[u] |= (1ULL << v);
            }
        }
        // Transitive closure (n <= 26).
        for (int k = 0; k < n; ++k) {
            uint64_t bit = 1ULL << k;
            for (int i = 0; i < n; ++i) {
                if (reach[i] & bit) reach[i] |= reach[k];
            }
        }

        bool goodLoop[26] = {};
        bool badCycle[26] = {};
        for (int v = 0; v < n; ++v) {
            goodLoop[v] = (rule[v].size() == 1 &&
                           (rule[v][0] - 'a') == v);
            bool onCycle = ((reach[v] >> v) & 1ULL) != 0;
            badCycle[v] = onCycle && !goodLoop[v];
        }

        bool finite[26] = {};
        for (int c = 0; c < n; ++c) {
            uint64_t fromC = reach[c];
            bool ok = true;
            for (int v = 0; v < n; ++v) {
                if (badCycle[v] &&
                    (v == c || ((fromC >> v) & 1ULL))) {
                    ok = false;
                    break;
                }
            }
            finite[c] = ok;
        }

        bool converges;
        if (finite[0]) {
            converges = true;
        } else {
            int nxt[26];
            bool hasFinitePrefix[26] = {};
            for (int d = 0; d < n; ++d) {
                if (finite[d]) continue;
                int firstColor = rule[d][0] - 'a';
                hasFinitePrefix[d] =
                    (firstColor >= 0 && firstColor < n && finite[firstColor]);

                int target = -1;
                for (char ch : rule[d]) {
                    int v = ch - 'a';
                    if (v >= 0 && v < n && !finite[v]) {
                        target = v;
                        break;
                    }
                }
                // A non-finite letter always has a non-finite descendant.
                // Fall back to itself only as a defensive guard.
                if (target == -1) target = d;
                nxt[d] = target;
            }

            int position[26];
            int path[26];
            for (int i = 0; i < 26; ++i) position[i] = -1;
            int pathLen = 0;
            int cur = 0;
            while (cur >= 0 && cur < n && position[cur] == -1) {
                position[cur] = pathLen;
                path[pathLen++] = cur;
                cur = nxt[cur];
            }

            if (cur < 0 || cur >= n) {
                // Should be unreachable with valid input.
                converges = true;
            } else {
                int start = position[cur];
                int cycleLen = pathLen - start;
                if (cycleLen == 1) {
                    converges = true;
                } else {
                    bool anyPrefix = false;
                    for (int i = start; i < pathLen; ++i) {
                        if (hasFinitePrefix[path[i]]) {
                            anyPrefix = true;
                            break;
                        }
                    }
                    converges = anyPrefix;
                }
            }
        }

        output += converges ? "YES\n" : "NO\n";
    }

    cout << output;
    return 0;
}
