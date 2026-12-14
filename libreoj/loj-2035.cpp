#include <bits/stdc++.h>
using namespace std;

/* Minimise sum of squares of the m segment lengths.
   dp[j][i] = min over k < i of dp[j-1][k] + (p[i]-p[k])^2
            = p[i]^2 + min over k of ( dp[j-1][k] + p[k]^2 - 2 p[k] p[i] )
   Prefix sums are strictly increasing, so slopes -2p[k] are strictly
   decreasing and queries p[i] are increasing: a monotone convex hull queue
   solves every layer in O(n).  Answer = m * best - (total)^2. */

struct Line {
    long long m, b;
    long long eval(long long x) const { return m * x + b; }
};

static inline bool bad(const Line& A, const Line& B, const Line& C) {
    /* slopes strictly decreasing: A.m > B.m > C.m; B useless if
       x(A,B) >= x(B,C) */
    return (__int128)(A.b - B.b) * (C.m - B.m) >= (__int128)(B.b - C.b) * (B.m - A.m);
}

int main() {
    int n, m;
    if (scanf("%d %d", &n, &m) != 1 + 1) return 0;
    vector<long long> p(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        long long a;
        if (scanf("%lld", &a) != 1) return 0;
        p[i] = p[i - 1] + a;
    }
    const long long INF = (long long)4e18;
    vector<long long> prev(n + 1, INF), cur(n + 1, INF);
    prev[0] = 0;
    vector<Line> hull;
    for (int j = 1; j <= m; ++j) {
        fill(cur.begin(), cur.end(), INF);
        hull.clear();
        size_t head = 0;
        for (int i = j; i <= n; ++i) {
            int k = i - 1;
            if (prev[k] < INF) {
                Line ln;
                ln.m = -2 * p[k];
                ln.b = prev[k] + p[k] * p[k];
                while (hull.size() >= head + 2 && bad(hull[hull.size() - 2], hull[hull.size() - 1], ln))
                    hull.pop_back();
                hull.push_back(ln);
            }
            while (hull.size() >= head + 2 && hull[head + 1].eval(p[i]) <= hull[head].eval(p[i]))
                ++head;
            if (head < hull.size())
                cur[i] = p[i] * p[i] + hull[head].eval(p[i]);
        }
        prev.swap(cur);
    }
    long long ans = (long long)m * prev[n] - p[n] * p[n];
    printf("%lld\n", ans);
    return 0;
}
