// LOJ 574 「LibreOJ NOI Round #2」黄金矿工
// 每条匹配 (矿工 x@u, 黄金 y@v) 的收益分解为 a_x + b_y：
//   a_x = P_x - D[u], b_y = Q_y + D[v]（D = 根到点边权和），要求 u 是 v 的祖先（含相等）。
// 于是问题 = 二分图最大权匹配（同一对独立相加，路径边可重复经过无冲突）。
// 本实现：最小费用流网络（源->黄金所在点 cap1 费用 -b；树上 子->父 cap INF 费用0；
// 矿工所在点->汇 cap1 费用 -a），每次操作后重跑 SSP(SPFA) 直到最短增广路费用 >= 0，
// 答案 = -总费用。正确性一般；复杂度 O(q^2 * V * E)，大数据会超时。
#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <vector>
#include <deque>
#include <algorithm>
using namespace std;

typedef long long ll;
static const ll INF = (1LL << 60);

static char *ibuf;
static size_t ipos, ilen;
static inline ll rd() {
    while (ipos < ilen && (ibuf[ipos] < '0' || ibuf[ipos] > '9') && ibuf[ipos] != '-') ipos++;
    bool neg = false;
    if (ipos < ilen && ibuf[ipos] == '-') { neg = true; ipos++; }
    ll x = 0;
    while (ipos < ilen && ibuf[ipos] >= '0' && ibuf[ipos] <= '9') { x = x * 10 + (ibuf[ipos] - '0'); ipos++; }
    return neg ? -x : x;
}

struct Edge { int to, cap; ll cost; int rev; };
struct MCMF {
    int n;
    vector<vector<Edge>> g;
    MCMF(int n) : n(n), g(n) {}
    void add(int u, int v, int cap, ll cost) {
        g[u].push_back({v, cap, cost, (int)g[v].size()});
        g[v].push_back({u, 0, -cost, (int)g[u].size() - 1});
    }
    ll run(int s, int t) {
        ll total = 0;
        vector<ll> dist(n);
        vector<int> pe(n), pv(n), inq(n);
        while (true) {
            fill(dist.begin(), dist.end(), INF);
            fill(inq.begin(), inq.end(), 0);
            dist[s] = 0;
            deque<int> q; q.push_back(s); inq[s] = 1;
            while (!q.empty()) {
                int u = q.front(); q.pop_front(); inq[u] = 0;
                for (int i = 0; i < (int)g[u].size(); i++) {
                    Edge &e = g[u][i];
                    if (e.cap > 0 && dist[u] + e.cost < dist[e.to]) {
                        dist[e.to] = dist[u] + e.cost;
                        pv[e.to] = u; pe[e.to] = i;
                        if (!inq[e.to]) { inq[e.to] = 1; q.push_back(e.to); }
                    }
                }
            }
            if (dist[t] == INF || dist[t] >= 0) break;
            int v = t;
            while (v != s) {
                Edge &e = g[pv[v]][pe[v]];
                e.cap -= 1;
                g[v][e.rev].cap += 1;
                v = pv[v];
            }
            total += dist[t];
        }
        return total;
    }
};

int main() {
    const size_t BUFSZ = 1u << 22;
    ibuf = (char *)malloc(BUFSZ);
    ilen = fread(ibuf, 1, BUFSZ, stdin);
    ipos = 0;
    int n = (int)rd(), q = (int)rd();
    vector<int> par(n + 1, 0);
    vector<ll> D(n + 1, 0);
    for (int i = 0; i < n - 1; i++) {
        int u = (int)rd(), v = (int)rd();
        ll c = rd();
        par[v] = u;
        D[v] = D[u] + c;
    }
    vector<int> ty(q), opu(q);
    vector<ll> opv(q);
    for (int i = 0; i < q; i++) { ty[i] = (int)rd(); opu[i] = (int)rd(); opv[i] = rd(); }

    const int S = 0, T = 1, BASE = 2;
    vector<int> minerNode, goldNode;
    vector<ll> minerA, goldB;
    vector<ll> ans(q, 0);

    for (int i = 0; i < q; i++) {
        int u = opu[i];
        ll val = opv[i];
        if (ty[i] == 1) { minerNode.push_back(u); minerA.push_back(val - D[u]); }
        else { goldNode.push_back(u); goldB.push_back(val + D[u]); }

        int N = BASE + n;
        MCMF mf(N);
        // 树边：子 -> 父（流量向上）
        for (int v = 1; v <= n; v++) if (par[v]) mf.add(BASE + v - 1, BASE + par[v] - 1, (int)1e9, 0);
        for (size_t k = 0; k < goldB.size(); k++)
            mf.add(S, BASE + goldNode[k] - 1, 1, -goldB[k]);
        for (size_t k = 0; k < minerA.size(); k++)
            mf.add(BASE + minerNode[k] - 1, T, 1, -minerA[k]);
        ll cost = mf.run(S, T);
        ans[i] = -cost;
    }
    char *out = (char *)malloc((size_t)q * 24 + 16);
    size_t on = 0;
    for (int i = 0; i < q; i++) {
        ll v = ans[i];
        if (v == 0) out[on++] = '0';
        else {
            char tmp[24]; int tn = 0;
            while (v > 0) { tmp[tn++] = char('0' + v % 10); v /= 10; }
            while (tn > 0) out[on++] = tmp[--tn];
        }
        out[on++] = '\n';
    }
    fwrite(out, 1, on, stdout);
    return 0;
}
