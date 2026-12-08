// UOJ #756 【UNR #6】面基之路 加强版
// 朴素版（网格离散化 + 反向 DP + 二分答案），用于本机验证与对拍。
// 模型（由两组官方样例双向确认）：
//   T = min_{x_1..x_k} max( L/a , max_i [ (L-s_i)/a + d(p_i,x_i)/b ] )
//   其中 L = d(1,x_1)+Σ d(x_i,x_{i+1})，s_i 为前缀路程，R_i = L-s_i 为后缀路程。
//   等价 M = a*T = min max( L , max_i [ R_i + (a/b) d(p_i,x_i) ] )。
// 离散化：把每条权 w 的边细分 w*D 段（段长 1/D），网格点集。
//   D 越大越接近真实（连续）解；样例的最优点全是网格点，故 D=360 时精确命中。
#include <bits/stdc++.h>
using namespace std;

static const double INF = 1e100;

int main() {
    int n, m;
    long long a, b;
    if (scanf("%d %d %lld %lld", &n, &m, &a, &b) != 4) return 1;
    vector<int> eu(m), ev(m);
    vector<long long> ew(m);
    long long sumw = 0;
    for (int i = 0; i < m; i++) {
        scanf("%d %d %lld", &eu[i], &ev[i], &ew[i]);
        eu[i]--; ev[i]--;
        sumw += ew[i];
    }
    int k;
    if (scanf("%d", &k) != 1) return 1;
    vector<int> p(k);
    for (int i = 0; i < k; i++) { scanf("%d", &p[i]); p[i]--; }

    // ---- 选细分密度 D（受节点数上限约束；不静默：把实际 D 打到 stderr）----
    const long long CAPNODE = 3000000;
#ifndef UOJ756_GRIDMAX
#define UOJ756_GRIDMAX 360
#endif
    long long D = UOJ756_GRIDMAX;
    if (sumw > 0) {
        long long room = CAPNODE - n;
        if (room / sumw < D) D = room / sumw;
    }
    if (D < 1) D = 1;
    if (D != UOJ756_GRIDMAX) fprintf(stderr, "[naive] grid D reduced to %lld\n", D);
    // 节点数硬上限：连 D=1 都放不下就明确 abort，绝不静默改答案
    {
        long long need = (long long)n + (sumw - (long long)m);  // D=1 时的节点数
        if (need > CAPNODE) {
            fprintf(stderr, "[naive] refuse: grid needs %lld nodes > cap %lld (D=1). abort\n",
                    need, CAPNODE);
            abort();
        }
    }

    // ---- 建细分图 ----
    int N = n;
    vector<vector<pair<int, double>>> adj(n);
    for (int i = 0; i < m; i++) {
        long long parts = ew[i] * D;         // 段数
        double seg = 1.0 / (double)D;        // 段长
        int prev = eu[i];
        for (long long j = 1; j < parts; j++) {
            int cur = N++;
            adj.push_back({});
            adj[prev].push_back({cur, seg});
            adj[cur].push_back({prev, seg});
            prev = cur;
        }
        adj[prev].push_back({ev[i], seg});
        adj[ev[i]].push_back({prev, seg});
    }
    // 二分答案用 double 距离足够（网格段长 1/D，D<=360）

    vector<vector<double>> dsrc;  // dsrc[i][x] = dist(p_i, x)，另有 dsrc[k] = dist(1, x)
    auto dijkstra = [&](int s) {
        vector<double> d(N, INF);
        priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;
        d[s] = 0; pq.push({0.0, s});
        while (!pq.empty()) {
            double dd = pq.top().first; int u = pq.top().second; pq.pop();
            if (dd > d[u] + 1e-15) continue;
            for (size_t ei = 0; ei < adj[u].size(); ++ei) {
                int v = adj[u][ei].first; double w = adj[u][ei].second;
                double nd = dd + w;
                if (nd < d[v] - 1e-15) { d[v] = nd; pq.push({nd, v}); }
            }
        }
        return d;
    };
    for (int i = 0; i < k; i++) dsrc.push_back(dijkstra(p[i]));
    vector<double> dstart = dijkstra(0);

    // 上界：x_i = p_i（网友原地等），M = d(1,p_1)+Σ d(p_i,p_{i+1})
    double ub = dstart[p[0]];
    for (int i = 0; i + 1 < k; i++) ub += dsrc[i][p[i + 1]];
    if (!(ub < 1e99)) { fprintf(stderr, "unreachable\n"); return 1; }
    double c = (double)a / (double)b;

    auto feasible = [&](double M) {
        vector<double> rho(N, INF);
        // 最后一层：R_k = 0，约束 c*d(p_k,x) <= M
        for (int x = 0; x < N; x++) {
            double di = dsrc[k - 1][x];
            if (c * di <= M) rho[x] = 0.0;
        }
        for (int i = k - 2; i >= 0; i--) {
            // rho = 多源最短路：min_y (rho[y] + d(x,y))
            vector<double> nd = rho;
            priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;
            for (int x = 0; x < N; x++) if (nd[x] < INF) pq.push({nd[x], x});
            while (!pq.empty()) {
                double dd = pq.top().first; int u = pq.top().second; pq.pop();
                if (dd > nd[u] + 1e-15) continue;
                for (size_t ei = 0; ei < adj[u].size(); ++ei) {
                    int v = adj[u][ei].first; double w = adj[u][ei].second;
                    double t = dd + w;
                    if (t < nd[v] - 1e-15) { nd[v] = t; pq.push({t, v}); }
                }
            }
            for (int x = 0; x < N; x++) {
                if (nd[x] >= INF) continue;
                if (nd[x] + c * dsrc[i][x] > M) nd[x] = INF;
            }
            rho.swap(nd);
        }
        double best = INF;
        for (int x = 0; x < N; x++) {
            if (rho[x] >= INF) continue;
            best = min(best, rho[x] + dstart[x]);
        }
        return best <= M;
    };

    double lo = 0.0, hi = ub;
    for (int it = 0; it < 200 && (hi - lo) > 1e-12 * std::max(1.0, hi); it++) {
        double mid = 0.5 * (lo + hi);
        if (feasible(mid)) hi = mid; else lo = mid;
    }
    printf("%.10f\n", hi / (double)a);
    return 0;
}
