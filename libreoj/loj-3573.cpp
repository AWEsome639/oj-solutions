#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll MOD = 1000000007LL;

struct Point { ll x, y; };

static ll cross(const Point& a, const Point& b) {
    return a.x * b.y - a.y * b.x;
}
static ll dot(const Point& a, const Point& b) {
    return a.x * b.x + a.y * b.y;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    cin >> n;
    vector<Point> p(n);
    for (int i = 0; i < n; ++i) cin >> p[i].x >> p[i].y;
    vector<ll> pw(n + 1);
    pw[0] = 1;
    for (int i = 1; i <= n; ++i) pw[i] = pw[i - 1] * 2 % MOD;

    ll ans = 0;
    for (int i = 0; i < n; ++i) {
        vector<Point> v;
        for (int j = 0; j < n; ++j) {
            if (j == i) continue;
            v.push_back({p[j].x - p[i].x, p[j].y - p[i].y});
        }
        int m = (int)v.size();
        auto half = [](const Point& a) {
            return (a.y > 0 || (a.y == 0 && a.x > 0)) ? 0 : 1;
        };
        sort(v.begin(), v.end(), [&](const Point& a, const Point& b) {
            int ha = half(a), hb = half(b);
            if (ha != hb) return ha < hb;
            return cross(a, b) > 0;
        });
        vector<Point> w = v;
        for (int t = 0; t < m; ++t) w.push_back(v[t]);
        ll h = 1; // empty subset of others
        int j = 0;
        for (int t = 0; t < m; ++t) {
            if (j < t + 1) j = t + 1;
            while (j < t + m && cross(w[t], w[j]) > 0) ++j;
            int c = j - t - 1;
            h = (h + pw[c]) % MOD;
        }
        ll contrib = (pw[n] - h % MOD + MOD) % MOD;
        ans = (ans + contrib) % MOD;
    }
    cout << ans << '\n';
    return 0;
}
// Time: O(n^2 log n), Memory: O(n)
