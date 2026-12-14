#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef unsigned long long ull;

ll solve1D(vector<pair<ll, ll>> segs, ll X, mt19937_64& rng) {
    int n = (int)segs.size();
    vector<ull> val(n);
    for (int i = 0; i < n; ++i) val[i] = rng();
    vector<pair<ll, ull>> ev;
    for (int i = 0; i < n; ++i) {
        ll a = min(segs[i].first, segs[i].second);
        ll b = max(segs[i].first, segs[i].second);
        ev.push_back({a, val[i]});
        ev.push_back({b, val[i]});
    }
    sort(ev.begin(), ev.end(), [](const pair<ll, ull>& x, const pair<ll, ull>& y) {
        return x.first < y.first;
    });
    unordered_map<ull, ll> best;
    ull H = 0;
    ll prev = 0;
    int i = 0;
    while (i < (int)ev.size()) {
        ll pos = ev[i].first;
        if (pos > prev) best[H] += pos - prev;
        while (i < (int)ev.size() && ev[i].first == pos) {
            H ^= ev[i].second;
            ++i;
        }
        prev = pos;
    }
    if (X > prev) best[H] += X - prev;
    ll ans = 0;
    for (auto& kv : best) ans = max(ans, kv.second);
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    ll X, Y;
    cin >> n >> X >> Y;
    vector<pair<ll, ll>> xs, ys;
    for (int i = 0; i < n; ++i) {
        ll x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        xs.push_back({min(x1, x2), max(x1, x2)});
        ys.push_back({min(y1, y2), max(y1, y2)});
    }
    mt19937_64 rng(20261212ULL);
    ll lx = solve1D(xs, X, rng);
    ll ly = solve1D(ys, Y, rng);
    cout << lx * ly << "\n";
    return 0;
}
// Time: O(n log n), Memory: O(n)
