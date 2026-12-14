#include <bits/stdc++.h>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    vector<array<long long, 3>> cnt(n);
    vector<long long> best(n);
    vector<bool> covered(3, false);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld %lld", &cnt[i][0], &cnt[i][1], &cnt[i][2]);
        total += cnt[i][0] + cnt[i][1] + cnt[i][2];
        int t = 0;
        for (int k = 1; k < 3; k++) if (cnt[i][k] > cnt[i][t]) t = k;
        best[i] = cnt[i][t];
        covered[t] = true;
    }
    long long kept = 0;
    for (int i = 0; i < n; i++) kept += best[i];

    // Only types that actually appear in the data must get at least one shelf.
    vector<long long> tot(3, 0);
    for (int i = 0; i < n; i++)
        for (int t = 0; t < 3; t++) tot[t] += cnt[i][t];

    vector<int> need;
    for (int t = 0; t < 3; t++) if (tot[t] > 0) need.push_back(t);

    // loss[i][t] = best[i] - cnt[i][t]  (cost of forcing shelf i to type t)
    // Each present type must own a shelf; owned shelves must be distinct.
    // Only the 3 cheapest shelves per type can ever matter (<=3 types).
    vector<vector<long long> > loss(n, vector<long long>(3));
    for (int i = 0; i < n; i++)
        for (int t = 0; t < 3; t++) loss[i][t] = best[i] - cnt[i][t];

    int k = (int)need.size();
    vector<vector<pair<long long, int> > > cand(k);
    for (int a = 0; a < k; a++) {
        int t = need[a];
        vector<pair<long long, int> > v;
        for (int i = 0; i < n; i++) v.push_back(make_pair(loss[i][t], i));
        int lim = min<int>(3, (int)v.size());
        partial_sort(v.begin(), v.begin() + lim, v.end());
        v.resize(lim);
        cand[a] = v;
    }

    long long bestCost = LLONG_MAX;
    vector<int> used;
    // brute force over the (<=3)^(<=3) injective combinations
    for (int a = 0; a < (k > 0 ? (int)cand[0].size() : 1); a++) {
        if (k == 0) { bestCost = 0; break; }
        for (int b = 0; b < (k > 1 ? (int)cand[1].size() : 1); b++) {
            if (k > 1 && cand[1][b].second == cand[0][a].second) continue;
            for (int c = 0; c < (k > 2 ? (int)cand[2].size() : 1); c++) {
                if (k > 2 && (cand[2][c].second == cand[0][a].second ||
                              cand[2][c].second == cand[1][b].second)) continue;
                long long cost = cand[0][a].first;
                if (k > 1) cost += cand[1][b].first;
                if (k > 2) cost += cand[2][c].first;
                bestCost = min(bestCost, cost);
            }
        }
    }
    kept -= bestCost;

    printf("%lld\n", total - kept);
    return 0;
}
// Time: O(n), Memory: O(n)
