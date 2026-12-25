#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int D, G;
    cin >> D >> G;
    vector<int> p(D), c(D);
    for (int i = 0; i < D; ++i) {
        cin >> p[i] >> c[i];
    }

    int ans = INT_MAX;
    // iterate over all subsets of full-completion
    for (int mask = 0; mask < (1 << D); ++mask) {
        int score = 0;
        int cnt = 0;
        // add full scores and bonuses for selected levels
        for (int i = 0; i < D; ++i) {
            if (mask & (1 << i)) {
                score += 100 * (i + 1) * p[i] + c[i];
                cnt += p[i];
            }
        }
        if (score >= G) {
            ans = min(ans, cnt);
            continue;
        }
        // need to add partial problems from the largest unselected level
        for (int i = D - 1; i >= 0; --i) {
            if (mask & (1 << i)) continue;
            // try to add as many as needed from this level
            int need = G - score;
            int per = 100 * (i + 1);
            int add = (need + per - 1) / per; // ceil
            if (add <= p[i]) {
                cnt += add;
                ans = min(ans, cnt);
            }
            // if we cannot finish with this level, we can add all and continue
            // but we only need to consider the case where we add all and then
            // maybe more from lower levels? Actually we already considered
            // adding all in the mask, so here we only need the partial case.
            // So break after trying this level.
            break;
        }
    }

    cout << ans << '\n';
    return 0;
}
