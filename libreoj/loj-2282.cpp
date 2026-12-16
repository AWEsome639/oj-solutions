#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct P { ll x, y; };

static ll cross(const P &o, const P &a, const P &b) {
    return (a.x - o.x) * (b.y - o.y) - (a.y - o.y) * (b.x - o.x);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N;
    if (!(cin >> N)) return 0;
    vector<P> pts;
    pts.reserve(N + 2);
    pts.push_back({0, 0});
    for (int i = 1; i <= N; ++i) {
        ll f;
        cin >> f;
        pts.push_back({(ll)i, f});
    }
    pts.push_back({(ll)N + 1, 0});

    // Upper convex hull (concave majorant) of (i, f(i)) with endpoints (0,0),(N+1,0).
    vector<P> hull;
    hull.reserve(N + 2);
    for (size_t k = 0; k < pts.size(); ++k) {
        const P &p = pts[k];
        while (hull.size() >= 2 &&
               cross(hull[hull.size() - 2], hull[hull.size() - 1], p) >= 0)
            hull.pop_back();
        hull.push_back(p);
    }

    int h = 0;
    string out;
    out.reserve((size_t)N * 8);
    for (int i = 1; i <= N; ++i) {
        while (h + 1 < (int)hull.size() && hull[h + 1].x < i) ++h;
        P a = hull[h], b = hull[h + 1];
        // Exact: y = (a.y * den + (b.y - a.y) * (i - a.x)) / den, den = b.x - a.x.
        ll den = b.x - a.x;
        ll num = a.y * den + (b.y - a.y) * (ll)(i - a.x);
        ll ans = (ll)(((__int128)num * 100000) / den);
        char buf[32];
        int len = 0;
        if (ans == 0) buf[len++] = '0';
        while (ans > 0) { buf[len++] = (char)('0' + ans % 10); ans /= 10; }
        while (len--) out.push_back(buf[len]);
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
// Time: O(N), Memory: O(N)
