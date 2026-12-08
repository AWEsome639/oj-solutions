// UOJ #747 【UNR #6】面基之路
//
// 题面形态：附件仅 ex_trip*.in/.ans（无 xxx.h、无 grader.cpp）=> 标准 IO，必须有 main。
//
// 关键结论（本题的坍缩）：
//   设 hehe 依次在 x_1..x_k 处与第 i 个网友面基，段长 L_i = d(x_{i-1}, x_i)（x_0 = 1）。
//   第 i 次面基时间 t_i >= max(前缀和 D_i, d(p_i, x_i))，要求 t_i + 后缀 S_i <= T。
//   由于 D_i + S_i = W（总路程），合法 iff
//        W <= T  且  对所有 i: d(p_i, x_i) + S_i <= T.
//   前向 DP：F_j(z) = min_{链} max(W_j, max_{i<=j}(d(p_i,x_i) + 后缀_{i->j}))，
//   递推 F_j(z) = min_y max(F_{j-1}(y) + d(y,z), d(p_j,z))。因 F 是 1-Lipschitz，
//   而 min_y max(A_y, c) = max(min_y A_y, c)、min_y (F(y)+d(y,z)) = F(z)，
//   故 F_j(z) = max(F_{j-1}(z), d(p_j,z))，逐层展开得
//        T = min_z max( d(1,z), max_i d(p_i,z) ).
//   即「点集 {1, p_1..p_k} 的绝对 1-中心半径」，与访问顺序、k 的大小都无关。
//   下界：取 z = x_k（最后一次面基位置）三角不等式即得上式；上界：所有人直奔 z 即可。
//
// 计算：k <= 20 => 对每个源做 Dijkstra；中心可能在边内部，于是对每条边精确最小化
//   f(y) = max_s min(P_s + y, Q_s - y),  y = 2x ∈ [0, 2w],  P_s = 2 d_su, Q_s = 2 d_sv + 2w;
//   输出即 max_s 2 d(s,z) 的最小值 = 2T（各候选点均为整数，见下）。
//   按各 source 的峰位 y_s = d_sv + w - d_su（整数）排序，段内 f 是「一条升线 vs 一条降线」
//   的 V 形，段内最优在交点 (b-a)/2（b,a 均偶 => 整数）或端点处，逐段取 min，O(k log k)/边。
//   峰值处值为 Q_s（偶数）、交点值 d_su + d_tv + w（整数），故 2T 一定取到整数。

#include <cstdio>
#include <cstdint>
#include <climits>
#include <vector>
#include <queue>
#include <utility>
#include <functional>
#include <algorithm>

using std::vector;
using std::pair;
using std::make_pair;
using std::priority_queue;
using std::greater;
using std::sort;
using std::max;
using std::min;
using std::printf;
using std::scanf;

typedef long long ll;
typedef pair<ll, int> pli;

static const ll INF = (ll)4e18;

// 单源最短路（非负权，二叉堆）
static void dijkstra(int src, int n, const vector<vector<pair<int, int> > > &adj, vector<ll> &dist) {
    dist.assign((size_t)n + 1, INF);
    priority_queue<pli, vector<pli>, greater<pli> > pq;
    dist[(size_t)src] = 0;
    pq.push(make_pair((ll)0, src));
    while (!pq.empty()) {
        pli cur = pq.top();
        pq.pop();
        ll d = cur.first;
        int u = cur.second;
        if (d != dist[(size_t)u]) continue;
        const vector<pair<int, int> > &nb = adj[(size_t)u];
        for (size_t i = 0; i < nb.size(); i++) {
            int v = nb[i].first;
            ll nd = d + (ll)nb[i].second;
            if (nd < dist[(size_t)v]) {
                dist[(size_t)v] = nd;
                pq.push(make_pair(nd, v));
            }
        }
    }
}

int main() {
    int n = 0, m = 0;
    if (scanf("%d %d", &n, &m) != 2) return 0;
    vector<int> eu((size_t)m), ev((size_t)m), ew((size_t)m);
    vector<vector<pair<int, int> > > adj((size_t)n + 1);
    for (int i = 0; i < m; i++) {
        int u = 0, v = 0, w = 0;
        if (scanf("%d %d %d", &u, &v, &w) != 3) return 0;
        eu[(size_t)i] = u;
        ev[(size_t)i] = v;
        ew[(size_t)i] = w;
        adj[(size_t)u].push_back(make_pair(v, w));
        adj[(size_t)v].push_back(make_pair(u, w));
    }
    int k = 0;
    if (scanf("%d", &k) != 1) return 0;
    vector<int> src;
    src.push_back(1);
    for (int i = 0; i < k; i++) {
        int p = 0;
        if (scanf("%d", &p) != 1) return 0;
        src.push_back(p);
    }
    sort(src.begin(), src.end());
    src.erase(std::unique(src.begin(), src.end()), src.end());
    int cnt = (int)src.size();

    // 每个源一次 Dijkstra
    vector<vector<ll> > D((size_t)cnt);
    for (int s = 0; s < cnt; s++) dijkstra(src[(size_t)s], n, adj, D[(size_t)s]);

    ll best = INF;

    // 顶点候选：2 * 偏心距
    for (int v = 1; v <= n; v++) {
        ll ecc = 0;
        for (int s = 0; s < cnt; s++) {
            ll dv = D[(size_t)s][(size_t)v];
            if (dv > ecc) ecc = dv;
        }
        ll cand = 2LL * ecc;
        if (cand < best) best = cand;
    }

    // 边内部候选：中心落在边 (u,v,w) 上时，令 y = 2x ∈ [0, 2w]，
    //   f(y) = max_s min(P_s + y, Q_s - y)，P_s = 2 d_su，Q_s = 2 (d_sv + w)。
    //   各 source 的峰位 y_s = d_sv + w - d_su（整数，三角不等式保证在 [0,2w] 内）。
    //   按峰位排序后，相邻峰位之间 f 是「一条升线 vs 一条降线」的 V 形，
    //   段内最优取交点 (b-a)/2（b,a 均偶 => 整数）或端点，逐段取 min。
    vector<ll> P((size_t)cnt), Q((size_t)cnt), key((size_t)cnt);
    vector<ll> pkSorted((size_t)cnt), preQ((size_t)cnt + 1), sufP((size_t)cnt + 1);
    vector<ll> bp((size_t)cnt + 2);
    for (int e = 0; e < m; e++) {
        int u = eu[(size_t)e], v = ev[(size_t)e], w = ew[(size_t)e];
        ll w2 = 2LL * (ll)w;
        for (int s = 0; s < cnt; s++) {
            ll du = D[(size_t)s][(size_t)u];
            ll dv = D[(size_t)s][(size_t)v];
            P[(size_t)s] = 2LL * du;
            Q[(size_t)s] = 2LL * (dv + (ll)w);
            ll pk = dv + (ll)w - du;          // 峰位 y = 2x
            if (pk < 0) pk = 0;
            if (pk > w2) pk = w2;
            key[(size_t)s] = pk * 32LL + (ll)s;   // 打包排序键（cnt <= 21 < 32）
        }
        sort(key.begin(), key.end());

        ll pre = -INF;
        preQ[0] = -INF;
        for (int i = 0; i < cnt; i++) {
            int s = (int)(key[(size_t)i] & 31LL);
            pkSorted[(size_t)i] = key[(size_t)i] >> 5;
            ll q = Q[(size_t)s];
            pre = (q > pre) ? q : pre;
            preQ[(size_t)i + 1] = pre;
        }
        pre = -INF;
        sufP[(size_t)cnt] = -INF;
        for (int i = cnt - 1; i >= 0; i--) {
            int s = (int)(key[(size_t)i] & 31LL);
            ll pv = P[(size_t)s];
            pre = (pv > pre) ? pv : pre;
            sufP[(size_t)i] = pre;
        }

        // 断点：0、各峰位、2w（去重）
        int nb = 0;
        bp[(size_t)nb++] = 0;
        for (int i = 0; i < cnt; i++) {
            if (bp[(size_t)nb - 1] != pkSorted[(size_t)i]) bp[(size_t)nb++] = pkSorted[(size_t)i];
        }
        if (bp[(size_t)nb - 1] != w2) bp[(size_t)nb++] = w2;

        for (int t = 0; t + 1 < nb; t++) {
            ll lo = bp[(size_t)t], hi = bp[(size_t)t + 1];
            // dec = {peak <= lo}，inc = {peak >= hi}
            int k1 = (int)(std::upper_bound(pkSorted.begin(), pkSorted.begin() + cnt, lo) - pkSorted.begin());
            int k2 = (int)(std::lower_bound(pkSorted.begin(), pkSorted.begin() + cnt, hi) - pkSorted.begin());
            ll a = (k2 < cnt) ? sufP[(size_t)k2] : -INF;
            ll b = (k1 > 0) ? preQ[(size_t)k1] : -INF;
            ll val;
            if (a > -INF && b > -INF) {
                ll ys = (b - a) / 2;
                if (ys < lo) ys = lo;
                if (ys > hi) ys = hi;
                ll x1 = a + ys, x2 = b - ys;
                val = (x1 > x2) ? x1 : x2;
            } else if (a > -INF) {
                val = a + lo;
            } else if (b > -INF) {
                val = b - hi;
            } else {
                continue;
            }
            if (val < best) best = val;
        }
    }

    printf("%lld\n", best);
    return 0;
}
