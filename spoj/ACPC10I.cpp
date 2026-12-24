#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
struct Pt { ll x, y; };
static ll cross(const Pt& a, const Pt& b, const Pt& c) {
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}
static bool properCross(const Pt& a, const Pt& b, const Pt& c, const Pt& d) {
    ll o1 = cross(a, b, c), o2 = cross(a, b, d);
    ll o3 = cross(c, d, a), o4 = cross(c, d, b);
    if (o1 == 0 || o2 == 0 || o3 == 0 || o4 == 0) return false;
    return ((o1 > 0) != (o2 > 0)) && ((o3 > 0) != (o4 > 0));
}
int main() {
    int N;
    ll C;
    int caseNo = 1;
    while (scanf("%d %lld", &N, &C) == 2) {
        if (N == 0 && C == 0) break;
        vector<Pt> p(N);
        for (int i = 0; i < N; ++i) scanf("%lld %lld", &p[i].x, &p[i].y);
        vector<vector<ll>> cost(N, vector<ll>(N));
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j) scanf("%lld", &cost[i][j]);
        static bool cr[8][8][8][8];
        memset(cr, 0, sizeof(cr));
        for (int a = 0; a < N; ++a)
            for (int b = 0; b < N; ++b) if (b != a)
                for (int c = 0; c < N; ++c) if (c != a && c != b)
                    for (int d = 0; d < N; ++d) if (d != a && d != b && d != c)
                        cr[a][b][c][d] = properCross(p[a], p[b], p[c], p[d]);
        vector<int> perm(N - 1);
        for (int i = 0; i < N - 1; ++i) perm[i] = i + 1;
        ll best = LLONG_MAX;
        do {
            vector<int> tour(N + 1);
            tour[0] = 0;
            for (int i = 0; i < N - 1; ++i) tour[i + 1] = perm[i];
            tour[N] = 0;
            ll total = 0;
            for (int i = 0; i < N; ++i) total += cost[tour[i]][tour[i + 1]];
            ll crossings = 0;
            for (int i = 0; i < N; ++i)
                for (int j = i + 1; j < N; ++j) {
                    int a = tour[i], b = tour[i + 1], c = tour[j], d = tour[j + 1];
                    if (a == c || a == d || b == c || b == d) continue;
                    if (cr[a][b][c][d]) ++crossings;
                }
            total += crossings * C;
            if (total < best) best = total;
        } while (next_permutation(perm.begin(), perm.end()));
        printf("%d. %lld\n", caseNo++, best);
    }
    return 0;
}
