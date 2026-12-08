// LOJ #3036 「JOISC 2019 Day3」指定城市 / Designated Cities
// C++14
//
// 模型：选 E 个城市集合 S。对每条边，若 S 在该边两侧都出现则两车道全免费；
//       否则自付「背离 S 的那一条车道」。故
//         cost(S) = Σ_{e∉T_S} lane(e, 背离 T_S 的方向)，T_S = S 的斯坦纳树。
// 结论 1：E 个城市 <=> 叶子数 <= E 的连通子树 T，cost(T)=Σ_{e∉T} lane(e,背离 T)。
// 结论 2：固定根 s ∈ T 时 cost(T) = B(s) - Σ_{e∈T} lane(e, 背离 s)，
//         于是「固定根」问题等价于「取 <=E-1 条 s 出发的路，最大化并集权」，
//         按叶子数 DP 的边际收益单调不增（凹），贪心精确：
//         即重链剖分后各链链和降序取前缀。
// 结论 3（根的选择）：令 phi(v) = B(v) - M(v)，M(v)=v 出发最大有向路径和，
//         取 u* = argmin phi（即最优二元组的一个端点）。对所有 E>=2，
//         ans[E] = B(u*) - (u* 为根时最大的 E-1 个链和之和)。
//         （E=1 单独取 min B(v)。）
// 复杂度 O(N log N + Q)，答案可达 4e14 用 long long。
#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 200005;

struct Edge {
    int to;
    int w;   // 从当前点走向 to 的车道代价
    int rw;  // 从 to 走回当前点的车道代价
};

static int n, q;
static vector<Edge> g[MAXN];
static int par[MAXN], parw[MAXN], revw[MAXN], ord_[MAXN];
static ll B[MAXN], downv[MAXN], upv[MAXN];
static ll dpv[MAXN];
static int heavy[MAXN];

static void rootAt(int root) {
    for (int i = 1; i <= n; i++) par[i] = 0;
    par[root] = -1;
    int head = 0, tail = 0;
    ord_[tail++] = root;
    while (head < tail) {
        int v = ord_[head++];
        for (size_t k = 0; k < g[v].size(); k++) {
            const Edge &e = g[v][k];
            if (e.to == par[v]) continue;
            par[e.to] = v;
            parw[e.to] = e.w;   // v -> e.to
            revw[e.to] = e.rw;  // e.to -> v
            ord_[tail++] = e.to;
        }
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n - 1; i++) {
        int a, b, c, d;
        if (scanf("%d %d %d %d", &a, &b, &c, &d) != 4) return 0;
        // c: a->b, d: b->a
        g[a].push_back(Edge{b, c, d});
        g[b].push_back(Edge{a, d, c});
    }

    // ---------- 1. 换根 DP 求 B[v]（只选 v 一个城市时的自付代价） ----------
    rootAt(1);
    B[1] = 0;
    for (int i = 1; i < n; i++) B[1] += (ll)parw[ord_[i]];
    for (int i = 1; i < n; i++) {
        int v = ord_[i];
        B[v] = B[par[v]] - (ll)parw[v] + (ll)revw[v];
    }
    ll minB = B[1];
    for (int v = 2; v <= n; v++) if (B[v] < minB) minB = B[v];

    // ---------- 2. 求 M[v] = max_z F(v->z)（v 出发有向路径最大和） ----------
    for (int i = n - 1; i >= 0; i--) {
        int v = ord_[i];
        ll best = 0;
        for (size_t k = 0; k < g[v].size(); k++) {
            const Edge &e = g[v][k];
            if (par[e.to] == v) {
                ll val = (ll)e.w + downv[e.to];
                if (val > best) best = val;
            }
        }
        downv[v] = best;
    }
    upv[ord_[0]] = 0;
    for (int i = 0; i < n; i++) {
        int v = ord_[i];
        ll b1 = 0, b2 = 0;
        int c1 = -1;
        for (size_t k = 0; k < g[v].size(); k++) {
            const Edge &e = g[v][k];
            if (par[e.to] == v) {
                ll val = (ll)e.w + downv[e.to];
                if (val > b1) { b2 = b1; b1 = val; c1 = e.to; }
                else if (val > b2) { b2 = val; }
            }
        }
        for (size_t k = 0; k < g[v].size(); k++) {
            const Edge &e = g[v][k];
            if (par[e.to] == v) {
                ll other = (e.to == c1) ? b2 : b1;
                ll cand = upv[v] > other ? upv[v] : other;
                upv[e.to] = (ll)e.rw + cand;  // e.rw: e.to -> v
            }
        }
    }

    // u* = argmin (B[v] - M[v])
    int ustar = 1;
    ll bestPhi = B[1] - (downv[1] > upv[1] ? downv[1] : upv[1]);
    for (int v = 2; v <= n; v++) {
        ll mv = downv[v] > upv[v] ? downv[v] : upv[v];
        ll phi = B[v] - mv;
        if (phi < bestPhi) { bestPhi = phi; ustar = v; }
    }

    // ---------- 3. 以 u* 为根：重链链和降序，前缀即贪心收益序列 ----------
    rootAt(ustar);
    for (int i = n - 1; i >= 0; i--) {
        int v = ord_[i];
        ll best = 0;
        int bc = -1;
        for (size_t k = 0; k < g[v].size(); k++) {
            const Edge &e = g[v][k];
            if (par[e.to] == v) {
                ll val = (ll)e.w + dpv[e.to];
                if (val > best) { best = val; bc = e.to; }
            }
        }
        dpv[v] = best;
        heavy[v] = bc;
    }
    vector<ll> chains;
    chains.reserve(n);
    chains.push_back(dpv[ustar]);  // 含 u* 的那条链
    for (int i = 1; i < n; i++) {
        int v = ord_[i];
        if (heavy[par[v]] != v) chains.push_back((ll)parw[v] + dpv[v]);
    }
    sort(chains.begin(), chains.end(), greater<ll>());

    int m = (int)chains.size();
    vector<ll> pref(m + 1, 0);
    for (int i = 0; i < m; i++) pref[i + 1] = pref[i] + chains[i];

    // ---------- 4. 回答询问 ----------
    vector<ll> ans(n + 1, 0);
    ans[1] = minB;
    for (int k = 2; k <= n; k++) {
        int t = k - 1;
        if (t > m) t = m;
        ans[k] = B[ustar] - pref[t];
    }

    if (scanf("%d", &q) != 1) return 0;
    for (int j = 0; j < q; j++) {
        int e;
        if (scanf("%d", &e) != 1) return 0;
        printf("%lld\n", ans[e]);
    }
    return 0;
}
