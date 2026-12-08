// LibreOJ #6045 「雅礼集训 2017 Day8」价
// C++14 | 最小割（Dinic） | 答案 = 最小权"紧集"
//
// ---------------------------------------------------------------------------
// 一、问题重写
//   二分图 G：左部 N 个药，右部 N 个药材。吃下的药集合 S，题设"药材并集大小 = |S|"
//   即 |N(S)| = |S|，称这种 S 为【紧集】。空集恒紧（0=0），对应"不吃药、体重不变"。
//   设 w(S) = Σ_{i∈S} P_i。题面"最好情况"= 体重增加最少 = 最小化，故
//       ans = min_{S 紧} w(S)        （含 S=∅，所以答案 ≤ 0）
//   ★ 样例校验方向：N=3, P=(-10,20,-3)，S={1,2} 紧且 w=+10；若取 max 应输出 10，
//     官方样例给 -3 ⇒ 确为 min，不是 max。（这一条是本题最容易读反的地方）
//
// 二、两个结构性质（自证）
//   (P1) Hall：题面保证存在完美匹配 ⇒ 对任意 S，|N(S)| ≥ |S|。
//        所以 |N(S)|-|S| 是非负惩罚量，紧集 = 让惩罚取 0 的集合。
//   (P2) 紧集对并、交封闭。设 S1,S2 紧：
//        N(S1∪S2)=N(S1)∪N(S2)，N(S1∩S2) ⊆ N(S1)∩N(S2)，故
//        |N(S1∪S2)|+|N(S1∩S2)| ≤ |N(S1)∪N(S2)|+|N(S1)∩N(S2)|
//                                   = |N(S1)|+|N(S2)| = |S1|+|S2|
//                                   = |S1∪S2|+|S1∩S2|
//        再由 (P1) 反方向 ≥，处处取等 ⇒ 交、并都紧。
//
// 三、最小割建模
//   源 s，汇 t；s→药 i 容量 c_i = BIG - P_i；药 i→药材 j（有边才连）容量 INF；
//   药材 j→t 容量 BIG。
//   任取割 (A,B)，s∈A、t∈B；S = A 中的药，T = A 中的药材。INF 边不可跨割 ⇒
//       N(S) ⊆ T.                                                (1)
//   割值 = Σ_{i∉S} c_i + |T|·BIG。因 BIG>0，(1) 下取 T=N(S) 最省（多一个药材净亏 BIG，
//   且不放松任何约束，注意药材侧没有任何"收益"），于是
//       cut(S) = BIG·N - totalP + BIG·(|N(S)|-|S|) + w(S),   totalP=Σ P_i   (2)
//   展开：Σ_{i∉S}(BIG-P_i) = BIG(N-|S|) - (totalP - w(S))，再加 BIG|N(S)|。
//
// 四、BIG 的取法（关键：不能小）
//   (P1) 给 |N(S)|-|S| ≥ 0，等号 ⇔ 紧。取 BIG = 1e9 > max_S |w(S)| = 3e8。
//   若 S 非紧，则 (2) 比 S=∅（值 BIG·N-totalP）至少多 BIG-3e8 = 7e8 > 0，永不最小。
//   ⇒ mincut = BIG·N - totalP + min_{S 紧} w(S)
//   ⇒ ans    = mincut - BIG·N + totalP        （S=∅ 也在最小化中，故 ans ≤ 0）
//
// 五、容量合法性与溢出
//   c_i = BIG - P_i ≥ 1e9-1e6 > 0；BIG > 0。流量上界 ≤ Σc_i < 3.1e11，
//   INF = 1e18 远大于任何有限割；Dinic 内只做 min、不做容量加和 ⇒ 不会溢出。
//   全程 long long；不做任何 clamp，答案可负直接输出。
//
// 六、复杂度
//   V = 2N+2 ≤ 602，E = Σt + 2N ≤ 90600。Dinic 层数极浅（s→药→药材→t 共 3 层）。
//   空间 O(V+E)；N=300 全连通实测 < 0.05 s。
// ---------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

static const ll BIG = 1000000000LL;            // 见"四"：必须 > 3e8
static const ll INF = 1000000000000000000LL;   // 1e18，> 任何有限割

struct Dinic {
    struct Edge { int to; ll cap; int rev; };
    vector<vector<Edge> > g;
    vector<int> lv, it;
    int n;
    explicit Dinic(int n_) : g(n_), lv(n_), it(n_), n(n_) {}

    void addEdge(int u, int v, ll c) {
        g[u].push_back((Edge){v, c, (int)g[v].size()});
        g[v].push_back((Edge){u, 0, (int)g[u].size() - 1});
    }

    bool bfs(int s, int t) {
        fill(lv.begin(), lv.end(), -1);
        queue<int> q;
        q.push(s);
        lv[s] = 0;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (size_t i = 0; i < g[v].size(); ++i) {
                const Edge &e = g[v][i];
                if (e.cap > 0 && lv[e.to] < 0) {
                    lv[e.to] = lv[v] + 1;
                    q.push(e.to);
                }
            }
        }
        return lv[t] >= 0;
    }

    ll dfs(int v, int t, ll f) {
        if (v == t) return f;
        for (int &i = it[v]; i < (int)g[v].size(); ++i) {
            Edge &e = g[v][i];
            if (e.cap > 0 && lv[e.to] == lv[v] + 1) {
                ll d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    return d;
                }
            }
        }
        return 0;
    }

    ll maxflow(int s, int t) {
        ll flow = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            for (;;) {
                ll f = dfs(s, t, INF);
                if (f == 0) break;
                flow += f;
            }
        }
        return flow;
    }
};

int main() {
    int N;
    if (scanf("%d", &N) != 1) return 0;

    int S = 0, T = 2 * N + 1;          // 药: 1..N, 药材: N+1..2N
    Dinic din(2 * N + 2);

    for (int i = 1; i <= N; ++i) {
        int t;
        if (scanf("%d", &t) != 1) return 0;
        for (int k = 0; k < t; ++k) {
            int h;
            if (scanf("%d", &h) != 1) return 0;
            din.addEdge(i, N + h, INF);   // 药 -> 药材：不可跨割
        }
    }

    vector<ll> P(N);
    ll totalP = 0;
    for (int i = 0; i < N; ++i) {
        if (scanf("%lld", &P[i]) != 1) return 0;
        totalP += P[i];
    }

    for (int i = 1; i <= N; ++i) din.addEdge(S, i, BIG - P[i - 1]);  // 源 -> 药
    for (int j = 1; j <= N; ++j) din.addEdge(N + j, T, BIG);         // 药材 -> 汇

    ll mincut = din.maxflow(S, T);
    ll ans = mincut - BIG * (ll)N + totalP;   // = min_{紧集} w(S)
    printf("%lld\n", ans);
    return 0;
}
