// UOJ #756 【UNR #6】面基之路 加强版 —— 连续化版（PWL 逐层传递）
// 模型：M = aT = min_{x_1..x_k} max( L , max_i [ R_i + c*d(p_i,x_i) ] )，c=a/b,
//        L = d(1,x_1)+S d(x_i,x_{i+1}), R_i = L - s_i。
// 判定：倒序 DP  rho_k(x)=0 on {c*d(p_k,x)<=M};  rho_i = cut_i( closure(rho_{i+1}) ).
//   closure = 1-Lipschitz 下包络（多源连续最短路）；cut = 只保留 rho+c*d(p_i,.)<=M 的点。
// 表示：每条边上存若干「连续 PWL 分段」（有限值），段外 = +inf（BIG）。斜率恒在 [-1,1]。
// 关键：closure 对单段 = 左伸斜率 -1 / 段内原样 / 右伸斜率 +1（不是两点锥！见 md 反例）。
#include <bits/stdc++.h>
using namespace std;
static const double BIG = 1e17;
static const double EPS = 1e-12;

struct PWL { vector<double> t, v; };   // 连续分段：t 递增，段内线性

static double pw(const PWL& f, double x) {
    if (f.t.empty()) return BIG;
    if (x <= f.t.front()) return f.v.front();
    if (x >= f.t.back())  return f.v.back();
    int lo = 0, hi = (int)f.t.size() - 1;
    while (hi - lo > 1) { int mid = (lo + hi) >> 1; if (f.t[mid] <= x) lo = mid; else hi = mid; }
    double r = (x - f.t[lo]) / (f.t[hi] - f.t[lo]);
    return f.v[lo] + r * (f.v[hi] - f.v[lo]);
}
struct Seg { double a, b, va, vb; };
static double segAt(const Seg& s, double x) {
    if (x <= s.a) return s.va;
    if (x >= s.b) return s.vb;
    double r = (x - s.a) / (s.b - s.a);
    return s.va + r * (s.vb - s.va);
}
// 若干连续分段的下包络（连续 PWL on [0,w]）：精确（含所有两两交点作为采样点）
static PWL lowerEnv(const vector<PWL>& ps, double w) {
    vector<Seg> cand;
    for (const auto& p : ps) {
        int m = (int)p.t.size();
        if (m == 0) continue;
        if (p.t[0] > EPS) cand.push_back({0.0, p.t[0], p.v[0] + p.t[0], p.v[0]});
        for (int i = 0; i + 1 < m; i++) cand.push_back({p.t[i], p.t[i+1], p.v[i], p.v[i+1]});
        if (p.t[m-1] < w - EPS) cand.push_back({p.t[m-1], w, p.v[m-1], p.v[m-1] + (w - p.t[m-1])});
    }
    if (cand.empty()) return PWL{{0.0, w}, {BIG, BIG}};
    vector<double> xs{0.0, w};
    for (auto& s : cand) { xs.push_back(s.a); xs.push_back(s.b); }
    for (size_t i = 0; i < cand.size(); i++) for (size_t j = i + 1; j < cand.size(); j++) {
        const Seg&A = cand[i], &B = cand[j];
        double lo = max(A.a, B.a), hi = min(A.b, B.b);
        if (lo >= hi - EPS) continue;
        double sa = (A.vb - A.va) / (A.b - A.a), sb = (B.vb - B.va) / (B.b - B.a);
        if (fabs(sa - sb) < 1e-15) continue;
        double ca = A.va - sa * A.a, cb = B.va - sb * B.a;
        double x = (cb - ca) / (sa - sb);
        if (x > lo + 1e-15 && x < hi - 1e-15) xs.push_back(x);
    }
    sort(xs.begin(), xs.end());
    vector<double> xx;
    for (double x : xs) {
        if (x < 0) x = 0; if (x > w) x = w;
        if (xx.empty() || x - xx.back() > 1e-13) xx.push_back(x);
    }
    vector<double> vv(xx.size());
    for (size_t k = 0; k < xx.size(); k++) {
        double best = BIG;
        for (auto& s : cand) {
            if (xx[k] < s.a - 1e-12 || xx[k] > s.b + 1e-12) continue;   // 段外不适用
            best = min(best, segAt(s, xx[k]));
        }
        vv[k] = best;
    }
    // 去掉共线冗余点
    PWL f; f.t.push_back(xx[0]); f.v.push_back(vv[0]);
    for (size_t k = 1; k < xx.size(); k++) {
        while (f.t.size() >= 2) {
            size_t m = f.t.size();
            double s1 = (f.v[m-1] - f.v[m-2]) / (f.t[m-1] - f.t[m-2]);
            double s2 = (vv[k] - f.v[m-1]) / (xx[k] - f.t[m-1]);
            if (fabs(s1 - s2) < 1e-13) { f.t.pop_back(); f.v.pop_back(); } else break;
        }
        f.t.push_back(xx[k]); f.v.push_back(vv[k]);
    }
    return f;
}
// G(t) = g(t) + c*min(du+t, dv+w-t)；只保留 G<=M 的点（可能多段）
static vector<PWL> cutPieces(const PWL& g, double du, double dv, double w, double c, double M) {
    double tp = (dv + w - du) * 0.5;            // tent 峰点
    if (tp < 0) tp = 0; if (tp > w) tp = w;
    auto tentAt = [&](double x) { return c * min(du + x, dv + (w - x)); };
    vector<double> bs{0.0, w, tp};
    for (double x : g.t) bs.push_back(x);
    sort(bs.begin(), bs.end());
    vector<double> xs;
    for (double x : bs) { if (x < 0) x = 0; if (x > w) x = w; if (xs.empty() || x - xs.back() > 1e-13) xs.push_back(x); }
    // 每个子区间上 G 线性：解 G<=M 的子区间
    vector<pair<double,double>> keep;
    auto gAt = [&](double x) { return pw(g, x); };
    for (size_t i = 0; i + 1 < xs.size(); i++) {
        double x0 = xs[i], x1 = xs[i+1];
        double g0 = gAt(x0) + tentAt(x0), g1 = gAt(x1) + tentAt(x1);
        if (g0 > BIG * 0.5 && g1 > BIG * 0.5) continue;
        double a = x0, b = x1;
        if (g0 > M && g1 > M) continue;
        if (g0 > M) { double r = (g0 - M) / (g0 - g1); a = x0 + r * (x1 - x0); }
        if (g1 > M) { double r = (g0 - M) / (g0 - g1); b = x0 + r * (x1 - x0); }
        if (b - a < 1e-14) continue;
        if (!keep.empty() && a - keep.back().second < 1e-12) keep.back().second = b;
        else keep.push_back({a, b});
    }
    vector<PWL> out;
    for (auto& iv : keep) {
        PWL p;
        p.t.push_back(iv.first); p.v.push_back(gAt(iv.first));
        for (double x : g.t) if (x > iv.first + 1e-13 && x < iv.second - 1e-13) { p.t.push_back(x); p.v.push_back(gAt(x)); }
        p.t.push_back(iv.second); p.v.push_back(gAt(iv.second));
        // 去冗余
        PWL q; q.t.push_back(p.t[0]); q.v.push_back(p.v[0]);
        for (size_t k = 1; k < p.t.size(); k++) {
            while (q.t.size() >= 2) {
                size_t m = q.t.size();
                double s1 = (q.v[m-1] - q.v[m-2]) / (q.t[m-1] - q.t[m-2]);
                double s2 = (p.v[k] - q.v[m-1]) / (p.t[k] - q.t[m-1]);
                if (fabs(s1 - s2) < 1e-13) { q.t.pop_back(); q.v.pop_back(); } else break;
            }
            q.t.push_back(p.t[k]); q.v.push_back(p.v[k]);
        }
        if (q.t.size() >= 2) out.push_back(q);
    }
    return out;
}

// ---------------- 自测 ----------------
static int selftest() {
    int fails = 0;
    auto chk = [&](const char* name, double got, double want, double tol) {
        bool ok = fabs(got - want) <= tol;
        if (!ok) fails++;
        printf("[%s] %-42s got=%.12f want=%.12f\n", ok ? " OK " : "FAIL", name, got, want);
    };
    // 用例 1：反例 w=10, alpha=0, beta=9, 裁剪区间 [1,9]
    //   原锥 C(t)=min(alpha+t, beta+w-t)=min(t,19-t)，在 [1,9] 上 C(t)=t；裁掉外面得单段 [(1,1),(9,9)]。
    //   闭包（1-Lipschitz 下包络）真实形态：t<1 斜率 -1（值 2-t），[1,9] 原样，t>9 斜率 +1（值 t）。
    //   手推：E(0)=1+1=2, E(1)=1, E(5)=5, E(9)=9, E(10)=9+1=10。
    //   错误做法「两点锥重建」= min(1+(t-1), 9+(9-t))：在 t=0 给 0（真值 2）——不连续也不正确。
    {
        PWL p{{1.0, 9.0}, {1.0, 9.0}};
        PWL e = lowerEnv({p}, 10.0);
        chk("反例 [1,9] 闭包 E(0)", pw(e, 0.0), 2.0, 1e-12);
        chk("反例 [1,9] 闭包 E(1)", pw(e, 1.0), 1.0, 1e-12);
        chk("反例 [1,9] 闭包 E(5)", pw(e, 5.0), 5.0, 1e-12);
        chk("反例 [1,9] 闭包 E(9)", pw(e, 9.0), 9.0, 1e-12);
        chk("反例 [1,9] 闭包 E(10)", pw(e, 10.0), 10.0, 1e-12);
        chk("两点锥误算 E(0)（应为 0，与真值 2 不同）", min(1.0 + (0.0-1.0), 9.0 + (9.0-0.0)), 0.0, 1e-12);
        // 密采样交叉验证：闭包 = min_y (f(y)+|x-y|)，y 在 [1,9] 上密采样
        double worst = 0;
        for (int k = 0; k <= 200; k++) {
            double x = 10.0 * k / 200.0, best = BIG;
            for (int j = 0; j <= 4000; j++) { double y = 1.0 + 8.0 * j / 4000.0; best = min(best, y + fabs(x - y)); }
            worst = max(worst, fabs(pw(e, x) - best));
        }
        chk("反例 密采样(brute force)最大偏差", worst, 0.0, 1e-4);
    }
    // 用例 2：单段裁剪后闭包（v 型）——[(6,2),(10,6)]：左伸 = 2+6-t = 8-t
    {
        PWL p{{6.0, 10.0}, {2.0, 6.0}};
        PWL e = lowerEnv({p}, 10.0);
        chk("单段 [(6,2),(10,6)] E(0)=8", pw(e, 0.0), 8.0, 1e-12);
        chk("单段 [(6,2),(10,6)] E(6)=2", pw(e, 6.0), 2.0, 1e-12);
        chk("单段 [(6,2),(10,6)] E(10)=6", pw(e, 10.0), 6.0, 1e-12);
        chk("两点锥误算 E(0)（应 8）", min(2.0 + (0.0-6.0), 6.0 + (10.0-0.0)), -4.0, 1e-12);
    }
    // 用例 3：min(两段) 精确交叉：段 A=(0,0)->(10,10)，段 B=(0,10)->(10,0) ⇒ min 在 t=5 处 =5
    {
        PWL a{{0.0, 10.0}, {0.0, 10.0}}, b{{0.0, 10.0}, {10.0, 0.0}};
        PWL e = lowerEnv({a, b}, 10.0);
        chk("min(两交叉段) E(0)", pw(e, 0.0), 0.0, 1e-12);
        chk("min(两交叉段) E(5)", pw(e, 5.0), 5.0, 1e-12);
        chk("min(两交叉段) E(10)", pw(e, 10.0), 0.0, 1e-12);
    }
    // 用例 4：cut 的多段性 + 值正确（g 双谷 + tent 单峰 ⇒ G 双谷）
    {
        PWL g{{0.0, 10.0}, {10.0, 10.0}};   // 常数 10
        auto ps = cutPieces(g, 0.0, 0.0, 10.0, 1.0, 12.0);  // tent = min(t,10-t)；G = 10+min(t,10-t) <= 12
        // 期望 t<=2 或 t>=8 两段，值恒 10
        chk("cut 段数（期望 2）", (double)ps.size(), 2.0, 0.0);
        if (ps.size() == 2) {
            chk("cut 段1 起点", ps[0].t.front(), 0.0, 1e-9);
            chk("cut 段1 终点", ps[0].t.back(), 2.0, 1e-9);
            chk("cut 段2 起点", ps[1].t.front(), 8.0, 1e-9);
            chk("cut 段2 终点", ps[1].t.back(), 10.0, 1e-9);
            chk("cut 值不变", ps[0].v[0], 10.0, 1e-9);
        }
    }
    printf(fails ? "SELFTEST FAILED (%d)\n" : "SELFTEST OK (%d fails)\n", fails);
    return fails ? 1 : 0;
}

// ---------------- 求解 ----------------
struct Edge { int u, v; double w; };

int main(int argc, char** argv) {
    if (argc > 1 && string(argv[1]) == "--selftest") return selftest();
    int n, m; long long A, B;
    if (scanf("%d %d %lld %lld", &n, &m, &A, &B) != 4) return 1;
    vector<Edge> ed(m);
    vector<vector<pair<int,int>>> adj(n);   // (to, edgeId)
    for (int i = 0; i < m; i++) {
        int u, v; long long w;
        if (scanf("%d %d %lld", &u, &v, &w) != 3) return 1;
        ed[i] = {u - 1, v - 1, (double)w};
        adj[u-1].push_back({v-1, i});
        adj[v-1].push_back({u-1, i});
    }
    int k; if (scanf("%d", &k) != 1) return 1;
    vector<int> p(k);
    for (int i = 0; i < k; i++) { if (scanf("%d", &p[i]) != 1) return 1; p[i]--; }
    const double c = (double)A / (double)B;

    // 顶点距离：d1 = dist(1,.)，dp[i] = dist(p_i,.)
    auto dijkstra = [&](int s) {
        vector<double> d(n, BIG);
        priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
        d[s] = 0; pq.push({0.0, s});
        while (!pq.empty()) {
            pair<double,int> top = pq.top(); pq.pop();
            double dd = top.first; int u = top.second;
            if (dd > d[u] + 1e-15) continue;
            for (size_t ei = 0; ei < adj[u].size(); ei++) {
                int v = adj[u][ei].first, eid = adj[u][ei].second;
                double nd = dd + ed[eid].w;
                if (nd < d[v] - 1e-15) { d[v] = nd; pq.push(make_pair(nd, v)); }
            }
        }
        return d;
    };
    vector<vector<double>> dp(k);
    for (int i = 0; i < k; i++) dp[i] = dijkstra(p[i]);
    vector<double> d1 = dijkstra(0);
    // 上界：原地等的走位
    double ub = d1[p[0]];
    for (int i = 0; i + 1 < k; i++) ub += dp[i][p[i+1]];
    if (!(ub < BIG * 0.5)) { fprintf(stderr, "unreachable\n"); return 1; }

    // 一条边上的「顶点线」分段
    auto linePiece = [&](double x, double y, double w) { return PWL{{0.0, w}, {x, y}}; };

    auto feasible = [&](double M) {
        vector<vector<PWL>> cur(m);
        // 末层：0 on {c*d(p_k,x) <= M}
        for (int e = 0; e < m; e++) {
            const Edge& E = ed[e];
            PWL zero{{0.0, E.w}, {0.0, 0.0}};
            cur[e] = cutPieces(zero, dp[k-1][E.u], dp[k-1][E.v], E.w, c, M);
        }
        vector<double> V(n);
        for (int layer = k - 1; layer >= 0; layer--) {
            // closure：边上局部包络 + 顶点多源最短路 + 与顶点线取 min
            vector<PWL> env(m);
            fill(V.begin(), V.end(), BIG);
            for (int e = 0; e < m; e++) {
                const Edge& E = ed[e];
                env[e] = lowerEnv(cur[e], E.w);
                V[E.u] = min(V[E.u], env[e].v.front());
                V[E.v] = min(V[E.v], env[e].v.back());
            }
            priority_queue<pair<double,int>, vector<pair<double,int>>, greater<pair<double,int>>> pq;
            for (int u = 0; u < n; u++) if (V[u] < BIG * 0.5) pq.push({V[u], u});
            while (!pq.empty()) {
                pair<double,int> top = pq.top(); pq.pop();
                double dd = top.first; int u = top.second;
                if (dd > V[u] + 1e-15) continue;
                for (size_t ei = 0; ei < adj[u].size(); ei++) {
                    int v = adj[u][ei].first, eid = adj[u][ei].second;
                    double nd = dd + ed[eid].w;
                    if (nd < V[v] - 1e-15) { V[v] = nd; pq.push(make_pair(nd, v)); }
                }
            }
            for (int e = 0; e < m; e++) {
                const Edge& E = ed[e];
                vector<PWL> ps = cur[e];
                ps.push_back(env[e]);
                if (V[E.u] < BIG * 0.5) ps.push_back(linePiece(V[E.u], V[E.u] + E.w, E.w));
                if (V[E.v] < BIG * 0.5) ps.push_back(linePiece(V[E.v] + E.w, V[E.v], E.w));
                PWL g = lowerEnv(ps, E.w);
                if (layer > 0) cur[e] = cutPieces(g, dp[layer-1][E.u], dp[layer-1][E.v], E.w, c, M);
                else { cur[e].clear(); cur[e].push_back(g); }   // 第 1 层（下标 0）之后不再裁剪
            }
            if (layer == 0) break;
        }
        // 收尾：min_x [rho_1(x) + d(1,x)] <= M ?（逐段线性 ⇒ 最小值在断点/峰点）
        double best = BIG;
        for (int e = 0; e < m; e++) {
            const Edge& E = ed[e];
            if (cur[e].empty()) continue;
            for (size_t pi = 0; pi < cur[e].size(); pi++) {
                const PWL& g = cur[e][pi];
                double du = d1[E.u], dv = d1[E.v];
                double tp = (dv + E.w - du) * 0.5;
                if (tp < 0) tp = 0; if (tp > E.w) tp = E.w;
                vector<double> xs{tp};
                for (double x : g.t) xs.push_back(x);
                for (size_t i = 0; i < xs.size(); i++) {
                    double x = xs[i];
                    if (x < g.t.front() - 1e-13 || x > g.t.back() + 1e-13) continue;
                    best = min(best, pw(g, x) + c * min(du + x, dv + (E.w - x)));
                }
            }
        }
        return best <= M * (1.0 + 1e-12) + 1e-12;
    };

    double lo = 0.0, hi = ub;
    for (int it = 0; it < 60; it++) {
        double mid = 0.5 * (lo + hi);
        if (feasible(mid)) hi = mid; else lo = mid;
    }
    printf("%.10f\n", hi / (double)A);
    return 0;
}
