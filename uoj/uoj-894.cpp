// UOJ #894 【NOI2024】百万富翁  (函数式交互: richest.h + grader.cpp, 无 main)
//
// 模型: 一轮(t 次 ask 调用算 1 轮)内所有询问非自适应, 对当前 c 个候选人建图 G,
//       一次比较 (u,v) 淘汰输家. 一轮后幸存者 = G 的独立集; 要保证 <= g 个幸存者,
//       必须 alpha(G) <= g. 由 Turan 定理, 最少比较数是把 c 分成 g 个尽量均匀的
//       团 (各组内两两全比), 费用 cost(c,g) = sum C(s_i,2) = q*c - g*q(q+1)/2,
//       q = floor(c/g). 于是一轮把 c 压到 g 的代价只取决于 (c,g), 8 轮的最优方案
//       就是 DP: min sum cost(c_{i-1},c_i), c_0 = N, c_8 = 1.
//
// N = 1e6 的最优序列 (官方题解最优值 s = 1099944, t = 8):
//   1e6 -> 5e5 -> 2.5e5 -> 1.25e5 -> 62500 -> 20833 -> 3472 -> 183 -> 1
//   代价 500000+250000+125000+62500+62502+52086+31203+16653 = 1099944
// 这里 1e6 直接写死该最优序列; 其他 N 用同样的代价模型做局部搜索得到计划.
// 注意: 一轮里"一次 ask 调用"可以带任意多对比较, 代价按对计数 (s += m).

#include "richest.h"
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;

static ll C2(ll x) { return x * (x - 1) / 2; }

// 把 c 个候选人分成 g 组(尽量均匀), 组内两两全比, 所需比较次数
static ll cost(ll c, ll g) {
    if (g <= 0 || g >= c) return 0;
    ll q = c / g, r = c % g;
    return r * C2(q + 1) + (g - r) * C2(q);
}

static ll totalCost(const vector<ll>& s) {
    ll t = 0;
    for (size_t i = 1; i < s.size(); i++) t += cost(s[i - 1], s[i]);
    return t;
}

static inline ll inc(ll a, ll x, ll b) { return cost(a, x) + cost(x, b); }

// 对序列 s[0..K] (s[0]=N, s[K]=1) 做逐坐标下降, 目标 sum cost
static ll descend(vector<ll>& s) {
    ll cur = totalCost(s);
    for (int it = 0; it < 80; it++) {
        bool imp = false;
        for (int i = 1; i < (int)s.size() - 1; i++) {
            ll lo = s[i + 1], hi = s[i - 1];   // 允许相等 = 空轮
            if (lo > hi) continue;
            ll old = inc(s[i - 1], s[i], s[i + 1]);
            ll bv = old, bx = s[i];
            for (ll x = lo; x <= hi; x++) {
                ll v = inc(s[i - 1], x, s[i + 1]);
                if (v < bv) { bv = v; bx = x; }
            }
            if (bv < old) { cur += bv - old; s[i] = bx; imp = true; }
        }
        if (!imp) break;
    }
    return cur;
}

static vector<ll> g_plan;      // 每轮的目标组数 (最后一个必须是 1)

static void buildPlan(int N, int T, ll S) {
    g_plan.clear();
    int K = min(T, 8);
    if (K <= 0) return;

    // 情况 A: 一轮全比就够, 且不会在 s 上丢分 (测试点 1: N=1000,T=1,S=499500)
    if (C2(N) <= S && (T == 1 || C2(N) <= 1099944LL)) {
        g_plan.push_back(1);
        return;
    }

    // 情况 B: N=1e6, 8 轮, 官方最优
    if (N == 1000000 && K >= 8) {
        static const ll p[8] = {500000, 250000, 125000, 62500, 20833, 3472, 183, 1};
        for (int i = 0; i < 8; i++) g_plan.push_back(p[i]);
        return;
    }

    // 情况 C: 一般 N, 用同一代价模型做多起点坐标下降
    vector<vector<ll> > starts;
    {   // 起点 1: 逐轮对半
        vector<ll> s; s.push_back(N);
        for (int i = 1; i < K; i++) {
            ll g = (s.back() + 1) / 2;
            if (g >= s.back()) g = s.back() - 1;
            if (g < 1) g = 1;
            s.push_back(g);
        }
        s.push_back(1);
        starts.push_back(s);
    }
    static const double rs[] = {1.5, 1.8, 2.1, 2.5, 3.0, 4.0};
    int ns = (N > 200000 ? 4 : 7);
    for (int t = 0; t < ns; t++) {
        double r = rs[t];
        vector<ll> s; s.push_back(N);
        for (int i = 1; i < K; i++) {
            ll g = (ll)((double)s.back() / r + 0.5);
            if (g >= s.back()) g = s.back() - 1;
            if (g < 1) g = 1;
            s.push_back(g);
        }
        s.push_back(1);
        starts.push_back(s);
    }
    ll best = (ll)4e18;
    vector<ll> bestS;
    for (size_t i = 0; i < starts.size(); i++) {
        vector<ll> s = starts[i];
        ll v = descend(s);
        if (v < best) { best = v; bestS = s; }
    }
    // 转成"每轮组数", 跳过空轮
    for (size_t i = 1; i < bestS.size(); i++) {
        if (bestS[i] >= bestS[i - 1]) continue;   // 空轮
        g_plan.push_back(bestS[i]);
    }
    if (g_plan.empty() || g_plan.back() != 1) g_plan.push_back(1);
}

int richest(int N, int T, int S) {
    static int cN = -1, cT = -1;
    static ll cS = -1;
    if (N != cN || T != cT || cS != (ll)S) {
        buildPlan(N, T, (ll)S);
        cN = N; cT = T; cS = S;
    }

    vector<char> lost(N, 0);
    vector<int> live(N);
    for (int i = 0; i < N; i++) live[i] = i;

    for (size_t pi = 0; pi < g_plan.size(); pi++) {
        ll c = (ll)live.size();
        if (c <= 1) break;
        ll g = g_plan[pi];
        if (g < 1) g = 1;
        if (g >= c) continue;             // 空轮: 不消耗 ask 次数
        vector<int> a, b;
        a.reserve((size_t)cost(c, g));
        b.reserve((size_t)cost(c, g));
        ll base = c / g, extra = c % g, pos = 0;
        for (ll gi = 0; gi < g; gi++) {
            ll sz = base + (gi < extra ? 1 : 0);
            for (ll x = 0; x < sz; x++)
                for (ll y = x + 1; y < sz; y++) {
                    a.push_back(live[pos + x]);
                    b.push_back(live[pos + y]);
                }
            pos += sz;
        }
        if (a.empty()) continue;          // 没有比较就不算一轮
        vector<int> res = ask(a, b);
        for (size_t k = 0; k < res.size(); k++) {
            int loser = (res[k] == a[k]) ? b[k] : a[k];
            lost[loser] = 1;
        }
        vector<int> nl;
        nl.reserve((size_t)g);
        for (size_t k = 0; k < live.size(); k++)
            if (!lost[live[k]]) nl.push_back(live[k]);
        live.swap(nl);
    }
    return live.empty() ? 0 : live[0];
}
