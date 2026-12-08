#include <cstdio>
#include <vector>
#include <algorithm>
#include <cmath>
using namespace std;
typedef long long ll;
typedef long double ld;

struct Line {
    ll a0, b0, c0;      // exact: a0*x + b0*y + c0 >= 0, direction d=(b0,-a0)
    ld a, b, c;         // normalized
};
static inline int halfOf(ll dx, ll dy) {
    if (dy > 0) return 0;
    if (dy == 0) return dx > 0 ? 0 : 1;
    return 1;
}
static bool cmpLine(const Line &l, const Line &r) {
    ll dx1 = l.b0, dy1 = -l.a0, dx2 = r.b0, dy2 = -r.a0;
    int h1 = halfOf(dx1, dy1), h2 = halfOf(dx2, dy2);
    if (h1 != h2) return h1 < h2;
    __int128 cr = (__int128)dx1 * dy2 - (__int128)dy1 * dx2;
    return cr > 0;
}
static bool sameDir(const Line &l, const Line &r) {
    ll dx1 = l.b0, dy1 = -l.a0, dx2 = r.b0, dy2 = -r.a0;
    if (halfOf(dx1, dy1) != halfOf(dx2, dy2)) return false;
    return (__int128)dx1 * dy2 - (__int128)dy1 * dx2 == 0;
}
static inline void normalize(Line &l) {
    ld h = sqrtl((ld)l.a0 * (ld)l.a0 + (ld)l.b0 * (ld)l.b0);
    l.a = (ld)l.a0 / h; l.b = (ld)l.b0 / h; l.c = (ld)l.c0 / h;
}
static inline ld ev(const Line &l, ld x, ld y) { return l.a * x + l.b * y + l.c; }
static inline bool onLeft(const Line &l, ld x, ld y) { return ev(l, x, y) >= -1e-7L; }
static inline void inter(const Line &l1, const Line &l2, ld &x, ld &y) {
    ld det = l1.a * l2.b - l2.a * l1.b;
    x = (l1.b * l2.c - l2.b * l1.c) / det;
    y = (l2.a * l1.c - l1.a * l2.c) / det;
}
int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    vector<ll> X(n), Y(n);
    for (int i = 0; i < n; i++) scanf("%lld %lld", &X[i], &Y[i]);
    ld polyArea = 0;
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        polyArea += (ld)X[i] * Y[j] - (ld)Y[i] * X[j];
    }
    polyArea /= 2.0L;
    if (polyArea < 0) polyArea = -polyArea;
    vector<Line> ls;
    ls.reserve(2 * n);
    // polygon edges: inside is left of (v_i -> v_{i+1})
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        ll dx = X[j] - X[i], dy = Y[j] - Y[i];
        // -dy*x + dx*y + (dy*x_i - dx*y_i) >= 0
        Line l; l.a0 = -dy; l.b0 = dx; l.c0 = dy * X[i] - dx * Y[i];
        if (l.a0 == 0 && l.b0 == 0) continue;
        ls.push_back(l);
    }
    // constraints: cross(v_i-P, v_{i+1}-P) >= cross(v0-P, v1-P)
    ll c01 = X[0] * Y[1] - Y[0] * X[1];
    ll dxr = X[1] - X[0], dyr = Y[1] - Y[0];
    for (int i = 1; i < n; i++) {
        int j = (i + 1) % n;
        ll ci = X[i] * Y[j] - Y[i] * X[j];
        ll A = (X[j] - X[i]) - dxr;      // coeff of P.y
        ll B = -((Y[j] - Y[i]) - dyr);   // coeff of P.x
        ll C = c01 - ci;
        // B*x + A*y - C >= 0
        Line l; l.a0 = B; l.b0 = A; l.c0 = -C;
        if (l.a0 == 0 && l.b0 == 0) {
            if (l.c0 < 0) { printf("0.0000\n"); return 0; }
            continue;
        }
        ls.push_back(l);
    }
    sort(ls.begin(), ls.end(), cmpLine);
    vector<Line> u;
    for (auto &l : ls) {
        if (!u.empty() && sameDir(u.back(), l)) {
            if (l.c0 < u.back().c0) u.back() = l;
        } else u.push_back(l);
    }
    for (auto &l : u) normalize(l);
    int m = (int)u.size();
    vector<Line> dq(m + 1);
    int head = 0, tail = 0;
    for (int i = 0; i < m; i++) {
        while (tail - head >= 2) {
            ld x, y; inter(dq[tail - 1], dq[tail - 2], x, y);
            if (!onLeft(u[i], x, y)) tail--; else break;
        }
        while (tail - head >= 2) {
            ld x, y; inter(dq[head], dq[head + 1], x, y);
            if (!onLeft(u[i], x, y)) head++; else break;
        }
        // note: circular array simplification: use a vector instead
        dq[tail++] = u[i];
        (void)i;
    }
    while (tail - head >= 3) {
        ld x, y; inter(dq[tail - 1], dq[tail - 2], x, y);
        if (!onLeft(dq[head], x, y)) tail--; else break;
    }
    while (tail - head >= 3) {
        ld x, y; inter(dq[head], dq[head + 1], x, y);
        if (!onLeft(dq[tail - 1], x, y)) head++; else break;
    }
    ld area = 0;
    int cnt = tail - head;
    if (cnt >= 3) {
        ld px = 0, py = 0, fx = 0, fy = 0;
        for (int i = 0; i < cnt; i++) {
            ld x, y;
            inter(dq[head + i], dq[head + (i + 1) % cnt], x, y);
            if (i == 0) { fx = x; fy = y; }
            else area += px * y - py * x;
            px = x; py = y;
        }
        area += px * fy - py * fx;
        area = fabsl(area) / 2.0L;
    }
    if (polyArea <= 0) { printf("0.0000\n"); return 0; }
    ld ratio = area / polyArea;
    if (ratio < 0) ratio = 0;
    if (ratio > 1) ratio = 1;
    printf("%.4Lf\n", ratio);
    return 0;
}
