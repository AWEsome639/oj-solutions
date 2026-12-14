#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef long double ld;

struct P { ll x, y; };

static ll cross(const P &o, const P &a, const P &b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    cin >> N;
    vector<P> pts;
    pts.push_back({0, 0});
    for (int i = 1; i <= N; ++i) {
        ll f;
        cin >> f;
        pts.push_back({(ll)i, f});
    }
    pts.push_back({(ll)N + 1, 0});

    vector<P> hull;
    for (const P &p : pts) {
        while (hull.size() >= 2 && cross(hull[hull.size() - 2], hull[hull.size() - 1], p) >= 0)
            hull.pop_back();
        hull.push_back(p);
    }

    int h = 0;
    for (int i = 1; i <= N; ++i) {
        while (h + 1 < (int)hull.size() && hull[h + 1].x < i) ++h;
        P a = hull[h], b = hull[h + 1];
        ld y;
        if (b.x == a.x) y = a.y;
        else y = (ld)a.y + (ld)(b.y - a.y) * (ld)(i - a.x) / (ld)(b.x - a.x);
        ll ans = (ll)floor(y * 100000.0L + 1e-9L);
        cout << ans << "\n";
    }
    return 0;
}
// Time: O(N), Memory: O(N)
