#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll t;
    cin >> n >> t;
    vector<pair<ll, ll>> jobs(n);
    for (int i = 0; i < n; ++i) cin >> jobs[i].first >> jobs[i].second;
    sort(jobs.begin(), jobs.end(), [](const pair<ll, ll> &x, const pair<ll, ll> &y) {
        return x.second < y.second;
    });
    ll now = 0;
    bool ok = true;
    for (auto &j : jobs) {
        ll start = max(now, j.first);
        ll finish = start + t;
        if (finish > j.second) { ok = false; break; }
        now = finish;
    }
    cout << (ok ? "yes" : "no") << '\n';
    return 0;
}
// Time: O(n log n), Memory: O(n)
