#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
typedef __int128 i128;

struct Interval {
    ll ln, ld; // left endpoint ln/ld
    ll rn, rd; // right endpoint rn/rd
};

static int n;
static ll h;
static vector<ll> x, y;
static vector<Interval> segs;

static inline i128 cross3(int a, int b, int c, const vector<ll>& X) {
    // (B-A) x (C-A) in (X,Y)
    return (i128)(X[b] - X[a]) * (y[c] - y[a]) - (i128)(y[b] - y[a]) * (X[c] - X[a]);
}

// compare slope(P->a) <= slope(P->b) where a,b are left of P in X coordinate
static inline bool slopeLE(int P, int a, int b, const vector<ll>& X) {
    // (y[a]-y[P])/(X[P]-X[a]) <= (y[b]-y[P])/(X[P]-X[b])
    return (i128)(y[a] - y[P]) * (X[P] - X[b]) <= (i128)(y[b] - y[P]) * (X[P] - X[a]);
}

// compute left tangent for valleys (X=x) or right tangent (X=-x)
static void scan(bool rightSide, const vector<ll>& X) {
    vector<int> hull;
    hull.reserve(n);
    int start = rightSide ? n : 1;
    int end = rightSide ? 0 : n + 1;
    int step = rightSide ? -1 : 1;
    for (int i = start; i != end; i += step) {
        bool valley = (i % 2 == 1) && (i != 1) && (i != n);
        if (valley) {
            // query tangent on hull (all already inserted points are on the correct side)
            int lo = 0, hi = (int)hull.size() - 1;
            while (lo < hi) {
                int mid = (lo + hi) >> 1;
                if (slopeLE(i, hull[mid], hull[mid + 1], X)) lo = mid + 1;
                else hi = mid;
            }
            int j = hull[lo];
            ll dy = y[j] - y[i];
            ll dx = X[i] - X[j];
            ll num = x[i] * dy;
            ll add = (h - y[i]) * dx;
            int idx = (i - 3) / 2;
            if (!rightSide) {
                segs[idx].ln = num - add;
                segs[idx].ld = dy;
            } else {
                segs[idx].rn = num + add;
                segs[idx].rd = dy;
            }
        }
        // insert point i into upper hull
        while (hull.size() >= 2) {
            int a = hull[hull.size() - 2], b = hull[hull.size() - 1];
            if (cross3(a, b, i, X) >= 0) hull.pop_back();
            else break;
        }
        hull.push_back(i);
    }
}

int main() {
    if (scanf("%d %lld", &n, &h) != 2) return 0;
    x.assign(n + 1, 0);
    y.assign(n + 1, 0);
    for (int i = 1; i <= n; i++) scanf("%lld %lld", &x[i], &y[i]);
    int k = (n - 3) / 2;
    if (k <= 0) { printf("0\n"); return 0; }
    segs.assign(k, Interval{0, 1, 0, 1});
    scan(false, x);
    vector<ll> negx(n + 1);
    for (int i = 1; i <= n; i++) negx[i] = -x[i];
    scan(true, negx);
    sort(segs.begin(), segs.end(), [](const Interval& a, const Interval& b) {
        return (i128)a.rn * b.rd < (i128)b.rn * a.rd;
    });
    int ans = 1;
    Interval last = segs[0];
    for (int i = 1; i < k; i++) {
        // if segs[i].l > last.r
        if ((i128)segs[i].ln * last.rd > (i128)last.rn * segs[i].ld) {
            ans++;
            last = segs[i];
        }
    }
    printf("%d\n", ans);
    return 0;
}
