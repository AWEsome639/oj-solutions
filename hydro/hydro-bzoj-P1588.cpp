#include <bits/stdc++.h>
using namespace std;

// Turnover statistics: for each i>1, b_i = min_{j<i} |a_j - a_i|; b_1 = a_1.
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    multiset<int> s;
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        int a;
        scanf("%d", &a);
        if (i == 0) {
            ans += a;
        } else {
            auto it = s.lower_bound(a);
            int best = INT_MAX;
            if (it != s.end()) best = min(best, abs(*it - a));
            if (it != s.begin()) { --it; best = min(best, abs(*it - a)); }
            ans += best;
        }
        s.insert(a);
    }
    printf("%lld\n", ans);
    return 0;
}
