#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

const int MAXN = 100005;

int n;
ll W, H;
struct Point { ll x, y, w; };
vector<Point> pts;
vector<ll> ys;

ll mx[4 * MAXN], lazy[4 * MAXN];

void apply(int o, ll v) {
    mx[o] += v;
    lazy[o] += v;
}

void pushDown(int o) {
    if (lazy[o] != 0) {
        apply(o << 1, lazy[o]);
        apply(o << 1 | 1, lazy[o]);
        lazy[o] = 0;
    }
}

void rangeAdd(int o, int l, int r, int ql, int qr, ll v) {
    if (ql <= l && r <= qr) {
        apply(o, v);
        return;
    }
    pushDown(o);
    int mid = (l + r) >> 1;
    if (ql <= mid) rangeAdd(o << 1, l, mid, ql, qr, v);
    if (qr > mid) rangeAdd(o << 1 | 1, mid + 1, r, ql, qr, v);
    mx[o] = max(mx[o << 1], mx[o << 1 | 1]);
}

void addPoint(const Point &p, ll sign) {
    int lo = upper_bound(ys.begin(), ys.end(), p.y - H) - ys.begin();
    int hi = upper_bound(ys.begin(), ys.end(), p.y) - ys.begin() - 1;
    if (lo <= hi) rangeAdd(1, 0, (int)ys.size() - 1, lo, hi, sign * p.w);
}

int main() {
    scanf("%d %lld %lld", &n, &W, &H);
    pts.resize(n);
    for (int i = 0; i < n; i++) {
        scanf("%lld %lld %lld", &pts[i].x, &pts[i].y, &pts[i].w);
        ys.push_back(pts[i].y);
    }
    sort(ys.begin(), ys.end());
    ys.erase(unique(ys.begin(), ys.end()), ys.end());
    sort(pts.begin(), pts.end(), [](const Point &a, const Point &b) {
        return a.x < b.x;
    });
    ll ans = 0;
    int r = 0;
    for (int l = 0; l < n; l++) {
        while (r < n && pts[r].x < pts[l].x + W) {
            addPoint(pts[r], 1);
            r++;
        }
        ans = max(ans, mx[1]);
        addPoint(pts[l], -1);
    }
    printf("%lld\n", ans);
    return 0;
}
// Time: O(n log n), Memory: O(n)
