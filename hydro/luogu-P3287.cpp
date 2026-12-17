#include <bits/stdc++.h>
using namespace std;

int main() {
    int n, K;
    if (scanf("%d %d", &n, &K) != 2) return 0;

    vector<int> a(n);
    int maxH = 1;
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
        if (a[i] > maxH) maxH = a[i];
    }

    // Any interval increment [l, r] can be extended to [l, n] without
    // breaking the final non-decreasing order, so we may assume all
    // operations are suffix increments.  Hence the total increment added
    // to the kept elements is non-decreasing along the sequence and never
    // exceeds K.  For a fixed kept subsequence the cheapest increments are
    // obtained greedily, and the minimum number of operations equals the
    // sum of the positive drops max(0, a[p] - a[q]).
    //
    // So we need the longest subsequence whose total positive drop is at
    // most K.  Let f(i, c) be that length for sequences ending at i with
    // budget c.  A previous element k may precede i when either
    //   (1) a[k] <= a[i] and the same budget c is reused, or
    //   (2) a[k] >  a[i] and the previous budget is c - (a[k] - a[i]).
    // Case (2) needs a[k] + (previous budget) == a[i] + c, so it becomes a
    // prefix maximum over the budget axis for the fixed diagonal a[i] + c.
    // Both cases are one-dimensional Fenwick trees storing prefix maxima.

    const int strideA = maxH + 2;   // Fenwick over heights, one row per budget
    const int strideH = K + 3;      // Fenwick over budgets, one row per diagonal
    vector<unsigned short> treeA((size_t)(K + 1) * strideA, 0);
    vector<unsigned short> treeH((size_t)(maxH + K + 2) * strideH, 0);

    vector<int> dp(K + 1, 0);
    int ans = 0;

    for (int i = 0; i < n; ++i) {
        const int ai = a[i];

        // Query phase: no value of element i is inserted yet.
        for (int c = 0; c <= K; ++c) {
            unsigned short best = 0;

            // Case (1): a[k] <= a[i] with the same budget c.
            {
                const unsigned short *t = &treeA[(size_t)c * strideA];
                int p = ai;
                while (p > 0) {
                    if (t[p] > best) best = t[p];
                    p -= p & -p;
                }
            }

            // Case (2): a[k] > a[i] on the diagonal a[i] + c.
            if (c > 0) {
                const unsigned short *t = &treeH[(size_t)(ai + c) * strideH];
                int p = c;
                while (p > 0) {
                    if (t[p] > best) best = t[p];
                    p -= p & -p;
                }
            }

            dp[c] = (int)best + 1;
            if (dp[c] > ans) ans = dp[c];
        }

        // Update phase: insert every state of element i.
        for (int c = 0; c <= K; ++c) {
            const unsigned short v = (unsigned short)dp[c];

            {
                unsigned short *t = &treeA[(size_t)c * strideA];
                int p = ai;
                while (p <= maxH) {
                    if (t[p] < v) t[p] = v;
                    p += p & -p;
                }
            }

            {
                unsigned short *t = &treeH[(size_t)(ai + c) * strideH];
                int p = c + 1;
                const int lim = K + 1;
                while (p <= lim) {
                    if (t[p] < v) t[p] = v;
                    p += p & -p;
                }
            }
        }
    }

    printf("%d\n", ans);
    return 0;
}
