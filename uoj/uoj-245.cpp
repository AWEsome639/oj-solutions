// UOJ #245 【UER #7】天路
// c_k = min over windows of length k of (max - min), k = 2..n, 5% relative error allowed.
// Method: multiplicative grid on t; g(t) = longest subarray with spread <= t, O(n) each.
//   c_k = min{ t in grid : g(t) >= k }.  Grid ratio 1.04 => error <= 4% < 5%.
// Complexity O(n * log_{1.04}(1e6)) ~ 3.5e7 ops, O(n) memory.
#include <cstdio>
#include <cstdlib>
#include <cstring>

static const int MAXN = 100000;
static const int MAXA = 1000000;
static const int MAXT = 2048;   // grid size: ~353 for D = 1e6, plenty of slack

static int n;
static int a[MAXN + 1];
static int th[MAXT];            // thresholds t_0 = 0 < t_1 < ...
static int gv[MAXT];            // gv[i] = g(th[i]), non-decreasing
static int dqmax[MAXN + 1];     // monotone deque buffers (reused per threshold)
static int dqmin[MAXN + 1];

// Longest subarray whose (max - min) <= t.
static int longest_within(int t) {
    int hmax = 0, tmax = 0, hmin = 0, tmin = 0;
    int left = 0, best = 0;
    for (int right = 0; right < n; ++right) {
        const int v = a[right];
        while (tmax > hmax && a[dqmax[tmax - 1]] <= v) --tmax;
        dqmax[tmax++] = right;
        while (tmin > hmin && a[dqmin[tmin - 1]] >= v) --tmin;
        dqmin[tmin++] = right;
        while (a[dqmax[hmax]] - a[dqmin[hmin]] > t) {
            if (dqmax[hmax] == left) ++hmax;
            if (dqmin[hmin] == left) ++hmin;
            ++left;
        }
        const int len = right - left + 1;
        if (len > best) best = len;
    }
    return best;
}

int main() {
    if (scanf("%d", &n) != 1) abort();
    if (n < 2 || n > MAXN) abort();                 // out of spec -> abort
    for (int i = 0; i < n; ++i) {
        long long x = 0;
        if (scanf("%lld", &x) != 1) abort();
        if (x < 1 || x > MAXA) abort();             // out of spec -> abort
        a[i] = (int)x;
    }
    int mn = a[0], mx = a[0];
    for (int i = 1; i < n; ++i) {
        if (a[i] < mn) mn = a[i];
        if (a[i] > mx) mx = a[i];
    }
    const int D = mx - mn;

    // c_2 = min adjacent gap. Any window of length >= 2 with spread <= t has a
    // length-2 subwindow with spread <= t, hence t < c_2  =>  g(t) < 2, i.e. no
    // k >= 2 can ever be answered by such a threshold: skip those sweeps.
    int c2 = 1 << 30;
    for (int i = 0; i + 1 < n; ++i) {
        int d = a[i + 1] - a[i];
        if (d < 0) d = -d;
        if (d < c2) c2 = d;
    }

    // Multiplicative grid: t = 0, then floor(1.04 t) + 1, last clamped to D.
    int cnt = 0;
    th[cnt++] = 0;
    {
        long long t = 0;
        while (t < D) {
            t = t * 104 / 100 + 1;
            if (t > D) t = D;
            th[cnt++] = (int)t;
        }
    }
    if (cnt > MAXT) abort();                        // defensive, unreachable

    for (int i = 0; i < cnt; ++i) {
        if (th[i] < c2) gv[i] = 0;              // proven: g(t) < 2, unusable
        else if (th[i] >= D) gv[i] = n;         // whole array fits: g = n
        else gv[i] = longest_within(th[i]);
    }

    // gv is non-decreasing in t; answer for k is the first grid point with g >= k.
    int idx = 0;
    for (int k = 2; k <= n; ++k) {
        while (idx < cnt && gv[idx] < k) ++idx;
        if (idx >= cnt) abort();                    // defensive: gv[last] == n
        printf("%d\n", th[idx]);
    }
    return 0;
}
