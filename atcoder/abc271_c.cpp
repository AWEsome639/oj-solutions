#include <bits/stdc++.h>
using namespace std;

// ABC271 C: check whether we can read volumes 1..x.
// Let c = number of distinct volumes <= x already owned. Missing volumes are
// x-c; each missing volume needs one operation (sell two spare books).
// Spare books are all N books except one copy of each of the c distinct useful
// volumes, so extras = N-c. Feasible iff N-c >= 2*(x-c).
// Feasibility is monotone in x, so binary search the maximum x.
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<long long> a(N);
    for (int i = 0; i < N; ++i) cin >> a[i];
    sort(a.begin(), a.end());
    vector<long long> uniq;
    for (long long v : a) {
        if (uniq.empty() || uniq.back() != v) uniq.push_back(v);
    }
    auto feasible = [&](long long x) {
        long long c = upper_bound(uniq.begin(), uniq.end(), x) - uniq.begin();
        long long missing = x - c;
        long long extras = (long long)N - c;
        return extras >= 2 * missing;
    };
    long long lo = 0, hi = N + 1; // lo feasible, hi infeasible
    while (hi - lo > 1) {
        long long mid = (lo + hi) / 2;
        if (feasible(mid)) lo = mid;
        else hi = mid;
    }
    cout << lo << '\n';
    return 0;
}
