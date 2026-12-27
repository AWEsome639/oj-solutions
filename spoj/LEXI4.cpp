#include <bits/stdc++.h>
using namespace std;

// Subsets of {1..n} in lexicographic order (prefix first, e.g. n=3:
// {}, {1}, {1,2}, {1,2,3}, {1,3}, {2}, {2,3}, {3}), cyclic.
// Successor in O(1): if empty -> {1}; else if back < n -> push back+1;
// else pop back (=n); if nonempty increment new back.
int main() {
    int t;
    if (scanf("%d", &t) != 1) return 0;
    while (t--) {
        int n, k;
        scanf("%d %d", &n, &k);
        int q;
        scanf("%d", &q);
        vector<int> S(q);
        for (int i = 0; i < q; ++i) scanf("%d", &S[i]);
        while (k--) {
            if (S.empty()) {
                S.push_back(1);
            } else if (S.back() < n) {
                S.push_back(S.back() + 1);
            } else {
                S.pop_back();
                if (!S.empty()) S.back()++;
            }
        }
        if (S.empty()) {
            puts("empty");
        } else {
            for (int i = 0; i < (int)S.size(); ++i) {
                if (i) putchar(' ');
                printf("%d", S[i]);
            }
            putchar('\n');
        }
    }
    return 0;
}
