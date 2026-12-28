// SPOJ PLAHTE - Sheets
// Oil spreads from (0,0) in 8 directions at speed 1: at time t the stained set
// is the Chebyshev ball { (x,y) : |x| <= t, |y| <= t }.
// Each sheet is an axis-aligned rectangle of unit cells [x1,x2] x [y1,y2]
// and does not contain cell (0,0).  Its stained area at time t is
//   g_x(t) * g_y(t),
// where g_[a,b](t) = max(0, min(b,t) - max(a,-t) + 1) is a piecewise-linear
// integer function of t.  The product is piecewise quadratic with O(1)
// breakpoints per sheet, so we accumulate second differences over t in
// [0, max query time] and sweep once.  Queries are strictly increasing.
#include <bits/stdc++.h>
using namespace std;

using i128 = __int128_t;
using i64 = long long;

struct Seg {
    int l, r;   // inclusive integer t range, within [0, T]
    i64 p, q;   // value(t) = p*t + q
};

// Piecewise-linear segments of g_[a,b](t) on [0, T] where g > 0.
static void buildSegs(i64 a, i64 b, int T, vector<Seg>& out) {
    out.clear();
    if (a > b || T < 0) return;
    auto push = [&](i64 L, i64 R, i64 p, i64 q) {
        if (L < 0) L = 0;
        if (R > (i64)T) R = T;
        if (L <= R) out.push_back({(int)L, (int)R, p, q});
    };
    if (a > 0) {
        // positive for t >= a
        if (a > T) return;
        push(a, min(b, (i64)T), 1, 1 - a);
        if (b + 1 <= T) push(b + 1, T, 0, b - a + 1);
    } else if (b < 0) {
        if (-b > T) return;
        push(-b, min(-a, (i64)T), 1, b + 1);
        if (-a + 1 <= T) push(-a + 1, T, 0, b - a + 1);
    } else {
        // a <= 0 <= b : g(t) = min(-a,t) + min(b,t) + 1
        i64 l = -a, r = b;
        i64 m = min(l, r), M = max(l, r);
        push(0, m, 2, 1);
        push(m + 1, M, 1, m + 1);
        push(M + 1, T, 0, l + r + 1);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    i64 N;
    if (!(cin >> N)) return 0;
    if (N < 0) N = 0;
    vector<array<i64, 4>> rects((size_t)N);
    for (i64 i = 0; i < N; ++i) {
        if (!(cin >> rects[i][0] >> rects[i][1] >> rects[i][2] >> rects[i][3])) return 0;
    }
    i64 M;
    if (!(cin >> M)) return 0;
    if (M < 0) M = 0;
    vector<i64> qs((size_t)M);
    int T = 0;
    for (i64 i = 0; i < M; ++i) {
        if (!(cin >> qs[i])) return 0;
        if (qs[i] > T) T = (int)min<i64>(qs[i], 2000000LL);
    }
    if (M == 0) return 0;
    if (T > 1000000) T = 1000000;  // problem guarantees t <= 1e6

    // delta over the second-difference array dd:
    //   dd[t] = sum_{i<=t} delta[i]
    // then V[t] = 2*V[t-1] - V[t-2] + dd[t]  (V[-1] = V[-2] = 0).
    // Using third-order differences: a constant range add to dd[l..r]
    // is delta[l] += v, delta[r+1] -= v; a point add to dd[t] is
    // delta[t] += v, delta[t+1] -= v.
    vector<i128> delta((size_t)T + 4, 0);

    auto addDelta = [&](int idx, i128 val) {
        if (idx < 0 || idx > T + 3) return;
        delta[idx] += val;
    };
    // Add constant val to dd[l..r]
    auto addDdRange = [&](int l, int r, i128 val) {
        if (l > r || r < 0 || l > T + 2) return;
        if (l < 0) l = 0;
        if (r > T + 2) r = T + 2;
        addDelta(l, val);
        addDelta(r + 1, -val);
    };
    auto addDdPoint = [&](int idx, i128 val) {
        if (idx < 0 || idx > T + 2) return;
        addDelta(idx, val);
        addDelta(idx + 1, -val);
    };

    vector<Seg> sg, sh;
    for (i64 i = 0; i < N; ++i) {
        i64 x1 = rects[i][0], y1 = rects[i][1], x2 = rects[i][2], y2 = rects[i][3];
        buildSegs(x1, x2, T, sg);
        if (sg.empty()) continue;
        buildSegs(y1, y2, T, sh);
        if (sh.empty()) continue;
        for (const Seg& a : sg) {
            for (const Seg& b : sh) {
                int L = max(a.l, b.l);
                int R = min(a.r, b.r);
                if (L > R) continue;
                i64 A64 = a.p * b.p;
                i64 B64 = a.p * b.q + b.p * a.q;
                i64 C64 = a.q * b.q;
                i128 A = A64, B = B64, C = C64;
                auto P = [&](i64 t) -> i128 {
                    return A * (i128)t * t + B * (i128)t + C;
                };
                if (R - L + 1 <= 4) {
                    for (int t = L; t <= R + 2 && t <= T + 2; ++t) {
                        i128 v = 0;
                        if (t >= L && t <= R) v += P(t);
                        if (t - 1 >= L && t - 1 <= R) v -= 2 * P(t - 1);
                        if (t - 2 >= L && t - 2 <= R) v += P(t - 2);
                        addDdPoint(t, v);
                    }
                } else {
                    // second difference of quadratic inside segment is constant 2A
                    addDdPoint(L, P(L));
                    addDdPoint(L + 1, P(L + 1) - 2 * P(L));
                    addDdRange(L + 2, R, 2 * A);
                    addDdPoint(R + 1, -2 * P(R) + P(R - 1));
                    addDdPoint(R + 2, P(R));
                }
            }
        }
    }

    vector<i128> V((size_t)T + 2, 0);
    i128 dd = 0, prev1 = 0, prev2 = 0;
    for (int t = 0; t <= T; ++t) {
        dd += delta[t];
        i128 cur = 2 * prev1 - prev2 + dd;
        V[t] = cur;
        prev2 = prev1;
        prev1 = cur;
    }

    // Output answers in the order given (queries strictly ascending).
    string out;
    out.reserve((size_t)M * 20);
    auto append128 = [&](i128 x) {
        if (x == 0) { out.push_back('0'); return; }
        if (x < 0) { out.push_back('-'); x = -x; }
        char buf[48];
        int len = 0;
        while (x > 0) { buf[len++] = char('0' + (int)(x % 10)); x /= 10; }
        for (int j = len - 1; j >= 0; --j) out.push_back(buf[j]);
    };
    for (i64 i = 0; i < M; ++i) {
        int t = (int)qs[i];
        if (t < 0) t = 0;
        if (t > T) t = T;
        append128(V[t]);
        out.push_back('\n');
    }
    cout << out;
    return 0;
}
