#include <bits/stdc++.h>
using namespace std;

int main() {
    int N, M;
    if (scanf("%d %d", &N, &M) != 2) return 0;
    vector<double> px(N + M), py(N + M);
    for (int i = 0; i < N; i++) { long long a, b; scanf("%lld %lld", &a, &b); px[i] = (double)a; py[i] = (double)b; }
    for (int i = 0; i < M; i++) { long long a, b; scanf("%lld %lld", &a, &b); px[N + i] = (double)a; py[N + i] = (double)b; }
    int K = N + M;
    auto dist = [&](int i, int j) -> double {
        double x1 = i < 0 ? 0.0 : px[i], y1 = i < 0 ? 0.0 : py[i];
        double x2 = j < 0 ? 0.0 : px[j], y2 = j < 0 ? 0.0 : py[j];
        return hypot(x1 - x2, y1 - y2);
    };
    int TM = 1 << N, CM = 1 << M;
    vector<double> dp((size_t)TM * CM * K, 1e30);
    auto idx = [&](int tm, int cm, int last) -> size_t {
        return ((size_t)tm * CM + cm) * K + last;
    };
    auto pc = [&](int m) { return __builtin_popcount((unsigned)m); };
    // first leg from the origin at speed 1
    for (int j = 0; j < K; j++) {
        int tm = j < N ? (1 << j) : 0;
        int cm = j < N ? 0 : (1 << (j - N));
        double d = dist(-1, j);
        size_t id = idx(tm, cm, j);
        if (d < dp[id]) dp[id] = d;
    }
    for (int tm = 0; tm < TM; tm++) {
        for (int cm = 0; cm < CM; cm++) {
            double sp = (double)(1 << pc(cm));
            for (int last = 0; last < K; last++) {
                double cur = dp[idx(tm, cm, last)];
                if (cur >= 1e29) continue;
                for (int j = 0; j < K; j++) {
                    int ntm = tm, ncm = cm;
                    if (j < N) {
                        if (tm >> j & 1) continue;
                        ntm = tm | (1 << j);
                    } else {
                        if (cm >> (j - N) & 1) continue;
                        ncm = cm | (1 << (j - N));
                    }
                    double nd = cur + dist(last, j) / sp;
                    size_t id = idx(ntm, ncm, j);
                    if (nd < dp[id]) dp[id] = nd;
                }
            }
        }
    }
    double ans = 1e30;
    int full = TM - 1;
    for (int cm = 0; cm < CM; cm++) {
        double sp = (double)(1 << pc(cm));
        for (int last = 0; last < K; last++) {
            double cur = dp[idx(full, cm, last)];
            if (cur >= 1e29) continue;
            double t = cur + dist(last, -1) / sp;
            if (t < ans) ans = t;
        }
    }
    printf("%.10f\n", ans);
    return 0;
}
