// UOJ #298 【CTSC2017】网络
// 标准 IO：附件仅有 ex_tree*.in/.ans，无 grader.cpp、无 xxx.h => 必须有 main
#include <cstdio>
#include <cstring>
#include <vector>
#include <algorithm>
#include <utility>

using namespace std;
typedef long long ll;

static const int MAXN = 100005;
static const ll NEG = -(1LL << 60);

int N;
ll L;
static vector<pair<int, ll> > g[MAXN];
static bool onPath[MAXN];
static bool vis[MAXN];
static bool inBr[MAXN];

int main() {
    while (true) {
        if (scanf("%d %lld", &N, &L) != 2) break;
        if (N == 0 && L == 0) break;
        for (int i = 0; i <= N; ++i) g[i].clear();
        for (int i = 1; i < N; ++i) {
            int a, b; ll l;
            scanf("%d %d %lld", &a, &b, &l);
            g[a].push_back(make_pair(b, l));
            g[b].push_back(make_pair(a, l));
        }
        if (N == 1) { printf("0\n"); continue; }

        static vector<ll> d;
        static vector<int> par, stk;
        d.assign(N + 1, -1); par.assign(N + 1, 0); stk.clear(); stk.reserve(N);

        int u = 1, v = 1;
        for (int pass = 0; pass < 2; ++pass) {
            int s = (pass == 0) ? 1 : u;
            for (int i = 0; i <= N; ++i) d[i] = -1;
            stk.clear(); stk.push_back(s); d[s] = 0; par[s] = 0;
            ll best = -1; int bnode = s;
            while (!stk.empty()) {
                int x = stk.back(); stk.pop_back();
                if (d[x] > best) { best = d[x]; bnode = x; }
                for (size_t e = 0; e < g[x].size(); ++e) {
                    int y = g[x][e].first;
                    if (d[y] < 0) { d[y] = d[x] + g[x][e].second; par[y] = x; stk.push_back(y); }
                }
            }
            if (pass == 0) u = bnode; else v = bnode;
        }

        vector<int> path;
        { int x = v; path.push_back(x); while (x != u) { x = par[x]; path.push_back(x); } }
        reverse(path.begin(), path.end());
        int k = (int)path.size();

        vector<ll> pos(k, 0);
        for (int i = 1; i < k; ++i) {
            int a = path[i - 1], b = path[i]; ll w = 0;
            for (size_t e = 0; e < g[a].size(); ++e) if (g[a][e].first == b) { w = g[a][e].second; break; }
            pos[i] = pos[i - 1] + w;
        }
        ll DORIG = pos[k - 1];
        for (int i = 0; i <= N; ++i) onPath[i] = false;
        for (int i = 0; i < k; ++i) onPath[path[i]] = true;

        // 挂载分支：高度 h[i]，以及挂载分量内部直径的最大值 Dh（不受新边影响）
        vector<ll> h(k, 0);
        ll Dh = 0;
        vector<int> buf; vector<ll> bud;
        for (int i = 0; i < k; ++i) {
            int p = path[i];
            ll h1 = 0, h2 = 0;
            for (size_t e = 0; e < g[p].size(); ++e) {
                int nb = g[p][e].first;
                if (onPath[nb]) continue;
                ll w0 = g[p][e].second;
                // 收集分支
                buf.clear(); bud.clear(); buf.push_back(nb); bud.push_back(w0);
                for (int t = 0; t <= N; ++t) inBr[t] = false;
                inBr[nb] = true;
                size_t pt = 0; ll bh = 0;
                while (pt < buf.size()) {
                    int x = buf[pt]; ll dx = bud[pt]; ++pt;
                    if (dx > bh) bh = dx;
                    for (size_t f = 0; f < g[x].size(); ++f) {
                        int y = g[x][f].first;
                        if (onPath[y] || inBr[y] || y == p) continue;
                        inBr[y] = true; buf.push_back(y); bud.push_back(dx + g[x][f].second);
                    }
                }
                // 分支内部直径：从最远点再走一遍
                ll bdiam = 0;
                if (buf.size() > 1) {
                    int A2 = nb; ll bd = -1;
                    for (size_t t = 0; t < buf.size(); ++t) { ll val = bud[t]; if (val > bd) { bd = val; A2 = buf[t]; } }
                    for (int t = 0; t <= N; ++t) vis[t] = false;
                    vis[A2] = true;
                    static vector<int> q1; static vector<ll> q2;
                    q1.clear(); q2.clear(); q1.push_back(A2); q2.push_back(0);
                    size_t p2 = 0; ll far = 0;
                    while (p2 < q1.size()) {
                        int x = q1[p2]; ll dx = q2[p2]; ++p2;
                        if (dx > far) far = dx;
                        for (size_t f = 0; f < g[x].size(); ++f) {
                            int y = g[x][f].first;
                            if (onPath[y] || vis[y] || y == p) continue;
                            vis[y] = true; q1.push_back(y); q2.push_back(dx + g[x][f].second);
                        }
                    }
                    bdiam = far;
                }
                if (bdiam > Dh) Dh = bdiam;
                if (bh > h1) { h2 = h1; h1 = bh; } else if (bh > h2) h2 = bh;
            }
            h[i] = h1;
            if (h1 + h2 > Dh) Dh = h1 + h2;
        }

        // 前缀/后缀量
        vector<ll> DL(k), DR(k);          // 到 a_i / a_j 方向的最大延伸（含自身挂载支）
        vector<ll> LD(k), RD(k);          // 投影段内原距离最大值
        {
            ll bm = NEG;
            for (int i = 0; i < k; ++i) {
                ll cur = h[i] - pos[i];
                bm = (i == 0) ? cur : max(bm, cur);
                DL[i] = pos[i] + bm;
            }
            ll bp = NEG;
            for (int i = k - 1; i >= 0; --i) {
                ll cur = h[i] + pos[i];
                bp = (i == k - 1) ? cur : max(bp, cur);
                DR[i] = bp - pos[i];
            }
            LD[0] = Dh;
            { ll bminus = h[0] - pos[0];
              for (int i = 1; i < k; ++i) {
                  LD[i] = max(LD[i - 1], bminus + h[i] + pos[i]);
                  bminus = max(bminus, h[i] - pos[i]);
              } }
            RD[k - 1] = Dh;
            { ll bplus = h[k - 1] + pos[k - 1];
              for (int i = k - 2; i >= 0; --i) {
                  RD[i] = max(RD[i + 1], bplus + h[i] - pos[i]);
                  bplus = max(bplus, h[i] + pos[i]);
              } }
        }

        // 稀疏表求区间最大 h
        int LOG = 1; while ((1 << LOG) <= k) ++LOG;
        vector<vector<ll> > sp(LOG, vector<ll>(k, 0));
        for (int i = 0; i < k; ++i) sp[0][i] = h[i];
        for (int j = 1; j < LOG; ++j)
            for (int i = 0; i + (1 << j) <= k; ++i)
                sp[j][i] = max(sp[j - 1][i], sp[j - 1][i + (1 << (j - 1))]);
        vector<int> lg2(k + 1, 0);
        for (int i = 2; i <= k; ++i) lg2[i] = lg2[i >> 1] + 1;
        #define RMAX(a,b) ({ int _a=(a),_b=(b); int _j=lg2[_b-_a+1]; max(sp[_j][_a], sp[_j][_b-(1<<_j)+1]); })

        // 二分答案
        ll lo = Dh, hi = DORIG;
        while (lo < hi) {
            ll D = lo + (hi - lo) / 2;
            // A <= Amax, B >= Bmin
            int Amax = -1;
            { int l = 0, r = k - 1, ans = -1;
              while (l <= r) { int m = (l + r) >> 1; if (LD[m] <= D) { ans = m; l = m + 1; } else r = m - 1; }
              Amax = ans; }
            int Bmin = -1;
            { int l = 0, r = k - 1, ans = -1;
              while (l <= r) { int m = (l + r) >> 1; if (RD[m] <= D) { ans = m; r = m - 1; } else l = m + 1; }
              Bmin = ans; }
            bool ok = false;
            if (Amax >= 0 && Bmin >= 0 && Amax >= Bmin) {
                for (int A = 0; A <= Amax && !ok; ++A) {
                    int loB = max(A, Bmin);
                    if (loB > k - 1) continue;
                    // 需要 B 满足：交叉项 / 半圈项 / 中间项
                    // 交叉项：DL[A]+DR[B]+min(pos[B]-pos[A], L) <= D ；随 B 大致递减
                    int b1 = -1;
                    { int l = loB, r = k - 1, ans = -1;
                      while (l <= r) { int m = (l + r) >> 1;
                          ll val = DL[A] + DR[m] + min(pos[m] - pos[A], L);
                          if (val <= D) { ans = m; r = m - 1; } else l = m + 1; }
                      b1 = ans; }
                    if (b1 < 0) continue;
                    // 半圈项：DL[A]+hm+half<=D 与 DR[B]+hm+half<=D 与 2hm+half<=D ；随 B 递增 -> 求最后一个可行
                    auto halfOk = [&](int m) -> bool {
                        ll half = (pos[m] - pos[A] + L) / 2;
                        ll hm = RMAX(A, m);
                        if (DL[A] + hm + half > D) return false;
                        if (DR[m] + hm + half > D) return false;
                        if (2 * hm + half > D) return false;
                        return true;
                    };
                    int b2 = -1;
                    { int l = b1, r = k - 1, ans = -1;
                      while (l <= r) { int m = (l + r) >> 1; if (halfOk(m)) { ans = m; l = m + 1; } else r = m - 1; }
                      b2 = ans; }
                    if (b2 >= b1) { ok = true; }
                }
            }
            if (ok) hi = D; else lo = D + 1;
            if (k == 1) break;
        }
        printf("%lld\n", lo);
    }
    return 0;
}
