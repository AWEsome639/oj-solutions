// LOJ 3994 "CSP-S 2023" Password Lock
//
// Problem. A five-dial lock starts at the correct password p. It is turned
// exactly once: either one dial is turned by a nonzero amount k (1..9), or two
// adjacent dials are turned by the same nonzero amount k, all modulo 10.
// Given n observed states (none equal to p), count the passwords p from which
// every observed state can be obtained by one such turn.
//
// Characterization. For a password p and a state s let
//     d[j] = (s[j] - p[j]) mod 10.
// A single-dial turn of dial j by k maps p to s iff d[j] = k and all other
// d[i] = 0. A two-adjacent-dial turn of (j, j+1) by k maps p to s iff
// d[j] = d[j+1] = k and all other d[i] = 0. Therefore p is compatible with s
// iff the number of nonzero d is exactly 1, or exactly 2 with the two
// positions adjacent and the two values equal. (k is nonzero, so the "all
// zero" vector, i.e. p == s, is correctly rejected; the statement guarantees
// observed states differ from p anyway.)
//
// Correctness of the enumeration. The program tries all 10^5 passwords and
// accepts p iff it is compatible with every state. By the characterization
// above that is exactly the definition of a valid answer, so the count is
// correct. No greedy or pruning is involved.
//
// Bound used only as a sanity check: a valid p must be able to reach s[0].
// The predecessors of one fixed state are the 5*9 = 45 one-dial turns plus
// the 4*9 = 36 two-adjacent-dial turns, and these 81 states are pairwise
// distinct (one-dial turns change one coordinate, two-dial turns change two).
// Hence the answer is at most 81 and fits easily in int.
//
// Complexity: O(10^5 * n * 5) time, O(n) memory; n <= 8, so at most 4*10^6
// inner steps. The defensive fopen below supports LOJ problems that run with
// the original file names (lock.in / lock.out) and falls back to stdio.

#include <cstdio>

static int n;
static int st[8][5];
static int pw[5];

static bool compatible(const int p[5], const int s[5]) {
    int nonzero = 0;
    int firstPos = -1;
    int firstDelta = 0;
    for (int j = 0; j < 5; ++j) {
        int d = (s[j] - p[j] + 10) % 10;
        if (d == 0) continue;
        if (nonzero == 0) {
            firstPos = j;
            firstDelta = d;
        } else if (nonzero == 1) {
            if (j != firstPos + 1 || d != firstDelta) return false;
        } else {
            return false;
        }
        ++nonzero;
    }
    return nonzero == 1 || nonzero == 2;
}

int main() {
    if (FILE *f = fopen("lock.in", "r")) {
        fclose(f);
        freopen("lock.in", "r", stdin);
        freopen("lock.out", "w", stdout);
    }
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < 5; ++j) {
            if (scanf("%d", &st[i][j]) != 1) return 0;
        }
    }

    int answer = 0;
    for (int code = 0; code < 100000; ++code) {
        int x = code;
        for (int j = 4; j >= 0; --j) {
            pw[j] = x % 10;
            x /= 10;
        }
        bool ok = true;
        for (int i = 0; i < n; ++i) {
            if (!compatible(pw, st[i])) {
                ok = false;
                break;
            }
        }
        if (ok) ++answer;
    }
    printf("%d\n", answer);
    return 0;
}
