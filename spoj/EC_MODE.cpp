#include <bits/stdc++.h>
using namespace std;
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    int tc = 0;
    while (T--) {
        int N, W, U, V;
        long long R;
        scanf("%d %lld %d %d %d", &N, &R, &W, &U, &V);
        vector<long long> x(N), y(N);
        for (int i = 0; i < N; ++i) scanf("%lld %lld", &x[i], &y[i]);
        vector<long double> best(N, 1e100L);
        vector<int> from(N, -1), used(N, 0);
        vector<tuple<long double,int,int>> mstEdges; // weight, isFiber, unused
        best[0] = 0;
        for (int it = 0; it < N; ++it) {
            int v = -1;
            for (int i = 0; i < N; ++i)
                if (!used[i] && (v == -1 || best[i] < best[v])) v = i;
            used[v] = 1;
            if (it > 0) {
                long long dx = x[v] - x[from[v]], dy = y[v] - y[from[v]];
                long long d2 = dx * dx + dy * dy;
                bool fiber = d2 > R * R;
                long double len = sqrtl((long double)d2);
                long double cost = (fiber ? (long double)V : (long double)U) * len;
                mstEdges.push_back({cost, fiber ? 1 : 0, 0});
            }
            for (int to = 0; to < N; ++to) {
                if (used[to]) continue;
                long long dx = x[to] - x[v], dy = y[to] - y[v];
                long long d2 = dx * dx + dy * dy;
                long long rr = R * R;
                bool fiber = d2 > rr;
                long double len = sqrtl((long double)d2);
                long double cost = (fiber ? (long double)V : (long double)U) * len;
                if (cost < best[to]) { best[to] = cost; from[to] = v; }
            }
        }
        sort(mstEdges.begin(), mstEdges.end(), [](auto &a, auto &b) {
            return get<0>(a) > get<0>(b);
        });
        long double A = 0, B = 0;
        for (int i = W - 1; i < (int)mstEdges.size(); ++i) {
            auto &e = mstEdges[i];
            if (get<1>(e)) B += get<0>(e);
            else A += get<0>(e);
        }
        ++tc;
        printf("Caso #%d: %.3Lf %.3Lf\n", tc, A, B);
    }
    return 0;
}
