#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 lll;

struct Vec {
    ll x, y;
};

static inline lll cross(const Vec &a, const Vec &b) {
    return (lll)a.x * b.y - (lll)a.y * b.x;
}

static inline lll dot(const Vec &a, const Vec &b) {
    return (lll)a.x * b.x + (lll)a.y * b.y;
}

static inline int half(const Vec &a) {
    return (a.y > 0 || (a.y == 0 && a.x > 0)) ? 0 : 1;
}

static bool polarLess(const Vec &a, const Vec &b) {
    int ha = half(a), hb = half(b);
    if (ha != hb) return ha < hb;
    lll c = cross(a, b);
    if (c != 0) return c > 0;
    return false;
}

static void printInt128(lll x) {
    if (x == 0) { putchar('0'); putchar('\n'); return; }
    char buf[50];
    int len = 0;
    while (x > 0) {
        buf[len++] = char('0' + (int)(x % 10));
        x /= 10;
    }
    while (len--) putchar(buf[len]);
    putchar('\n');
}

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<Vec> v;
    v.reserve(n);
    for (int i = 0; i < n; i++) {
        ll x, y;
        scanf("%lld %lld", &x, &y);
        if (x == 0 && y == 0) continue;
        Vec w;
        w.x = x;
        w.y = y;
        v.push_back(w);
    }
    if (v.empty()) {
        puts("0");
        return 0;
    }
    sort(v.begin(), v.end(), polarLess);
    // Merge vectors of identical direction (positive multiples) into one group.
    vector<Vec> g;
    g.reserve(v.size());
    for (size_t i = 0; i < v.size(); i++) {
        if (!g.empty() && cross(g.back(), v[i]) == 0 && dot(g.back(), v[i]) > 0) {
            g.back().x += v[i].x;
            g.back().y += v[i].y;
        } else {
            g.push_back(v[i]);
        }
    }
    int m = (int)g.size();
    vector<Vec> d(2 * m);
    for (int i = 0; i < m; i++) {
        d[i] = g[i];
        d[i + m] = g[i];
    }
    vector<ll> px(2 * m + 1, 0), py(2 * m + 1, 0);
    for (int i = 0; i < 2 * m; i++) {
        px[i + 1] = px[i] + d[i].x;
        py[i + 1] = py[i] + d[i].y;
    }
    lll ans = 0;
    // Type A: open half-plane window [l, l+pi) (strictly less than pi).
    int r = 0;
    for (int l = 0; l < m; l++) {
        if (r < l) r = l;
        while (r + 1 < l + m && cross(d[l], d[r + 1]) > 0) r++;
        ll sx = px[r + 1] - px[l];
        ll sy = py[r + 1] - py[l];
        lll val = (lll)sx * sx + (lll)sy * sy;
        if (val > ans) ans = val;
    }
    // Type B: open half-plane window (theta_t - pi, theta_t) for "next" group t;
    // includes groups whose angular distance to t is in (0, pi] (exact opposite allowed).
    int left = 0;
    for (int t = m; t < 2 * m; t++) {
        if (left < t - m + 1) left = t - m + 1;
        while (left < t) {
            lll c = cross(d[left], d[t]);
            if (c > 0 || (c == 0 && dot(d[left], d[t]) < 0)) break;
            left++;
        }
        if (left <= t - 1) {
            ll sx = px[t] - px[left];
            ll sy = py[t] - py[left];
            lll val = (lll)sx * sx + (lll)sy * sy;
            if (val > ans) ans = val;
        }
    }
    printInt128(ans);
    return 0;
}
