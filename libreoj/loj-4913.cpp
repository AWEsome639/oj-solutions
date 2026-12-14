#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

struct Vec {
    ll x, y;
    double ang;
};

ll cross(const Vec &a, const Vec &b) {
    return a.x * b.y - a.y * b.x;
}

ll dot(const Vec &a, const Vec &b) {
    return a.x * b.x + a.y * b.y;
}

bool inHalf(const Vec &a, const Vec &b) {
    ll c = cross(a, b);
    if (c > 0) return true;
    if (c < 0) return false;
    return dot(a, b) > 0;
}

int main() {
    int n;
    scanf("%d", &n);
    vector<Vec> v;
    for (int i = 0; i < n; i++) {
        ll x, y;
        scanf("%lld %lld", &x, &y);
        if (x == 0 && y == 0) continue;
        Vec w;
        w.x = x;
        w.y = y;
        w.ang = atan2((double)y, (double)x);
        if (w.ang < 0) w.ang += 2.0 * acos(-1.0);
        v.push_back(w);
    }
    int m = (int)v.size();
    if (m == 0) {
        printf("0\n");
        return 0;
    }
    sort(v.begin(), v.end(), [](const Vec &a, const Vec &b) {
        return a.ang < b.ang;
    });
    vector<Vec> d(2 * m);
    for (int i = 0; i < m; i++) {
        d[i] = v[i];
        d[i + m] = v[i];
    }
    vector<ll> px(2 * m + 1, 0), py(2 * m + 1, 0);
    for (int i = 0; i < 2 * m; i++) {
        px[i + 1] = px[i] + d[i].x;
        py[i + 1] = py[i] + d[i].y;
    }
    ll ans = 0;
    int j = 0;
    for (int i = 0; i < m; i++) {
        if (j < i + 1) j = i + 1;
        while (j < i + m && inHalf(d[i], d[j])) {
            j++;
        }
        ll sx = px[j] - px[i];
        ll sy = py[j] - py[i];
        ans = max(ans, sx * sx + sy * sy);
    }
    printf("%lld\n", ans);
    return 0;
}

// Time: O(n log n), Memory: O(n)
