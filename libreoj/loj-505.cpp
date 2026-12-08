// LOJ 505 「LibreOJ β Round」ZQC 的游戏
// ZQC 吃光自己范围内的食物 => 她的最终质量 W1 是确定的。
// 其他玩家各自最多吃 W1-w_i；ZQC 范围外但有人能吃到的食物必须被吃光。
// 判定这类运输问题是否有解 = 最大流是否满流。
#include <cstdio>
#include <cstring>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
typedef long long ll;

struct Dinic {
    struct E { int to, rev; ll cap; };
    vector<vector<E> > g;
    vector<int> lvl, it;
    Dinic(int n) : g(n), lvl(n), it(n) {}
    void add(int u, int v, ll c) {
        g[u].push_back({v, (int)g[v].size(), c});
        g[v].push_back({u, (int)g[u].size() - 1, 0});
    }
    bool bfs(int s, int t) {
        fill(lvl.begin(), lvl.end(), -1);
        queue<int> q; lvl[s] = 0; q.push(s);
        while (!q.empty()) {
            int u = q.front(); q.pop();
            for (auto &e : g[u])
                if (e.cap > 0 && lvl[e.to] < 0) { lvl[e.to] = lvl[u] + 1; q.push(e.to); }
        }
        return lvl[t] >= 0;
    }
    ll dfs(int u, int t, ll f) {
        if (u == t) return f;
        for (int &i = it[u]; i < (int)g[u].size(); i++) {
            E &e = g[u][i];
            if (e.cap > 0 && lvl[e.to] == lvl[u] + 1) {
                ll d = dfs(e.to, t, min(f, e.cap));
                if (d > 0) { e.cap -= d; g[e.to][e.rev].cap += d; return d; }
            }
        }
        return 0;
    }
    ll maxflow(int s, int t) {
        ll f = 0;
        while (bfs(s, t)) {
            fill(it.begin(), it.end(), 0);
            while (ll d = dfs(s, t, (ll)1 << 60)) f += d;
        }
        return f;
    }
};

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<ll> px(n), py(n), pw(n), pr(n);
        for (int i = 0; i < n; i++) scanf("%lld %lld %lld %lld", &px[i], &py[i], &pw[i], &pr[i]);
        vector<ll> fx(m), fy(m), fw(m);
        for (int j = 0; j < m; j++) scanf("%lld %lld %lld", &fx[j], &fy[j], &fw[j]);
        auto inRange = [](ll x1, ll y1, ll r, ll x2, ll y2) {
            ll dx = x1 - x2, dy = y1 - y2;
            return dx * dx + dy * dy <= r * r;
        };
        // ZQC 的最终质量
        ll W1 = pw[0];
        vector<char> taken(m, 0);
        for (int j = 0; j < m; j++)
            if (inRange(px[0], py[0], pr[0], fx[j], fy[j])) { taken[j] = 1; W1 += fw[j]; }
        // 建图: 0 = 源, 1..m 食物, m+1..m+n 玩家(0..n-1), 最后 sink
        int S = 0, baseF = 1, baseP = 1 + m, TT = 1 + m + n;
        Dinic din(TT + 1);
        ll need = 0;
        bool ok = true;
        for (int i = 1; i < n; i++)
            if (pw[i] > W1) { ok = false; break; }  // 已经比 ZQC 重
        for (int j = 0; j < m && ok; j++) {
            if (taken[j]) continue;
            bool any = false;
            for (int i = 1; i < n; i++) {
                if (inRange(px[i], py[i], pr[i], fx[j], fy[j])) {
                    any = true;
                    din.add(baseF + j, baseP + i, fw[j]);
                }
            }
            if (any) { din.add(S, baseF + j, fw[j]); need += fw[j]; }
        }
        if (ok) {
            for (int i = 1; i < n; i++) din.add(baseP + i, TT, W1 - pw[i]);
            ll f = din.maxflow(S, TT);
            ok = (f == need);
        }
        puts(ok ? "ZQC! ZQC!" : "qaq");
    }
    return 0;
}
