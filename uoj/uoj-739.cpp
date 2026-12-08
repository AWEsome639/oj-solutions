// UOJ #739 【统一省选2022】最大权独立集问题
// O(n^2) tree DP.  f[u][v] (lca(u,v)=x): min cost to delete all edges inside sub_x
// plus edge (x,fa_x), swapping a_u out of sub_x and routing the incoming value to v;
// cost of the incoming value itself is deferred (added as a[?]*depth when it is known).
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <algorithm>
#include <vector>
#include <utility>

typedef long long ll;
static const ll INF = (ll)4e17;   // real answers <= 1e9*5000*5000 = 2.5e16

static int n;
static ll a[5005];
static std::vector<int> son_[5005];
static int dep_[5005];
static std::vector<int> sub_[5005];
static std::vector<std::pair<int, int> > vec_[5005];
static std::vector<ll> f_;        // (n+1) x (n+1) flat
static std::vector<ll> mn1, mn2;

static int gW;
static inline ll *F(int u) { return f_.data() + (size_t)u * (size_t)gW; }
static inline void chk(ll &x, ll y) { if (y < x) x = y; }

// dep_/sub_/vec_ precomputation
static void dfs1(int x) {
    sub_[x].push_back(x);
    for (size_t t = 0; t < son_[x].size(); ++t) {
        int y = son_[x][t];
        dep_[y] = dep_[x] + 1;
        dfs1(y);
        for (size_t q = 0; q < sub_[y].size(); ++q) sub_[x].push_back(sub_[y][q]);
    }
    for (size_t q = 0; q < sub_[x].size(); ++q) {
        int y = sub_[x][q];
        vec_[x].push_back(std::make_pair(x, y));
        vec_[x].push_back(std::make_pair(y, x));
    }
    if (son_[x].size() == 2u) {
        int y0 = son_[x][0], y1 = son_[x][1];
        for (size_t p = 0; p < sub_[y0].size(); ++p)
            for (size_t q = 0; q < sub_[y1].size(); ++q) {
                vec_[x].push_back(std::make_pair(sub_[y0][p], sub_[y1][q]));
                vec_[x].push_back(std::make_pair(sub_[y1][q], sub_[y0][p]));
            }
    }
}

static void dfs2(int x) {
    if (son_[x].empty()) { F(x)[x] = a[x]; return; }
    for (size_t t = 0; t < son_[x].size(); ++t) dfs2(son_[x][t]);

    if (son_[x].size() == 1u) {
        int s = son_[x][0];
        for (size_t t = 0; t < vec_[s].size(); ++t) {
            int v = vec_[s][t].first, i = vec_[s][t].second;
            chk(F(x)[v], F(i)[v] + a[x]);                                    // u = x
            int u = v;
            chk(F(u)[x], F(u)[i] + a[x] * (ll)(dep_[i] - dep_[x]) + a[u]);    // v = x
        }
        return;
    }

    int y0 = son_[x][0], y1 = son_[x][1];

    // ---- case u != x, v != x : order (x,y1), (x,fa), (x,y2)
    for (size_t t = 0; t < sub_[x].size(); ++t) { int y = sub_[x][t]; mn1[y] = mn2[y] = INF; }
    for (size_t t = 0; t < vec_[y0].size(); ++t) { int j = vec_[y0][t].first, k = vec_[y0][t].second; chk(mn1[k], F(j)[k]); }
    for (size_t t = 0; t < vec_[y1].size(); ++t) { int j = vec_[y1][t].first, k = vec_[y1][t].second; chk(mn1[k], F(j)[k]); }
    for (size_t t = 0; t < vec_[x].size(); ++t) {
        int i = vec_[x][t].first, k = vec_[x][t].second;
        if (i != x && k != x) chk(mn2[i], a[i] * (ll)(dep_[k] - dep_[x]) + mn1[k]);
    }
    for (size_t t = 0; t < vec_[y0].size(); ++t) { int v = vec_[y0][t].first, i = vec_[y0][t].second; chk(F(x)[v], a[x] + F(i)[v] + mn2[i]); }
    for (size_t t = 0; t < vec_[y1].size(); ++t) { int v = vec_[y1][t].first, i = vec_[y1][t].second; chk(F(x)[v], a[x] + F(i)[v] + mn2[i]); }

    // ---- case u = x : order (x,fa), (x,y1), (x,y2)
    for (size_t t = 0; t < sub_[x].size(); ++t) { int y = sub_[x][t]; mn1[y] = mn2[y] = INF; }
    for (size_t t = 0; t < vec_[y0].size(); ++t) { int j = vec_[y0][t].first, k = vec_[y0][t].second; chk(mn1[j], F(j)[k] + a[x] * (ll)(dep_[k] - dep_[x])); }
    for (size_t t = 0; t < vec_[y1].size(); ++t) { int j = vec_[y1][t].first, k = vec_[y1][t].second; chk(mn1[j], F(j)[k] + a[x] * (ll)(dep_[k] - dep_[x])); }
    for (size_t t = 0; t < vec_[x].size(); ++t) {
        int i = vec_[x][t].first, j = vec_[x][t].second;
        if (i != x && j != x) chk(mn2[i], a[j] * (ll)(dep_[i] - dep_[x]) + mn1[j]);
    }
    for (size_t t = 0; t < vec_[y0].size(); ++t) { int u = vec_[y0][t].first, i = vec_[y0][t].second; chk(F(u)[x], a[u] + F(u)[i] + mn2[i]); }
    for (size_t t = 0; t < vec_[y1].size(); ++t) { int u = vec_[y1][t].first, k = vec_[y1][t].second; chk(F(u)[x], a[u] + F(u)[k] + mn2[k]); }

    // ---- case v = x : order (x,y2), (x,y1), (x,fa)
    for (size_t t = 0; t < sub_[x].size(); ++t) { int y = sub_[x][t]; mn1[y] = mn2[y] = INF; }
    for (size_t t = 0; t < vec_[y0].size(); ++t) {
        int u = vec_[y0][t].first, i = vec_[y0][t].second;
        chk(mn1[u], F(u)[i] + a[x] * (ll)(dep_[i] - dep_[x]) + a[u]);
        chk(mn2[i], F(u)[i]);
    }
    for (size_t t = 0; t < vec_[y1].size(); ++t) {
        int u = vec_[y1][t].first, i = vec_[y1][t].second;
        chk(mn1[u], F(u)[i] + a[x] * (ll)(dep_[i] - dep_[x]) + a[u]);
        chk(mn2[i], F(u)[i]);
    }
    for (size_t t = 0; t < vec_[x].size(); ++t) {
        int u = vec_[x][t].first, v = vec_[x][t].second;
        if (u != x && v != x) chk(F(u)[v], mn1[u] + mn2[v]);
    }
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 1; i <= n; ++i) { long long x; if (scanf("%lld", &x) != 1) return 0; a[i] = x; }
    for (int i = 2; i <= n; ++i) { int c; if (scanf("%d", &c) != 1) return 0; son_[c].push_back(i); }
    if (n == 1) { printf("0\n"); return 0; }

    gW = n + 1;
    f_.assign((size_t)gW * (size_t)gW, INF);
    mn1.assign(gW, INF);
    mn2.assign(gW, INF);

    dfs1(1);
    for (size_t t = 0; t < son_[1].size(); ++t) dfs2(son_[1][t]);

    ll ans = INF;
    if (son_[1].size() == 1u) {
        int s = son_[1][0];
        for (size_t t = 0; t < vec_[s].size(); ++t) {
            int u = vec_[s][t].first, v = vec_[s][t].second;
            chk(ans, F(u)[v] + a[1] * (ll)(dep_[v] - dep_[1]));
        }
    } else {
        int y0 = son_[1][0], y1 = son_[1][1];
        for (int rep = 0; rep < 2; ++rep) {
            for (size_t t = 0; t < sub_[1].size(); ++t) { int y = sub_[1][t]; mn1[y] = mn2[y] = INF; }
            for (size_t t = 0; t < vec_[y0].size(); ++t) { int i = vec_[y0][t].first, j = vec_[y0][t].second; chk(mn1[i], F(i)[j] + a[1] * (ll)(dep_[j] - dep_[1])); }
            for (size_t t = 0; t < vec_[y1].size(); ++t) { int k = vec_[y1][t].first, l = vec_[y1][t].second; chk(mn2[l], F(k)[l]); }
            for (size_t t = 0; t < vec_[1].size(); ++t) {
                int i = vec_[1][t].first, l = vec_[1][t].second;
                if (i != 1 && l != 1) chk(ans, mn1[i] + mn2[l] + a[i] * (ll)(dep_[l] - dep_[1]));
            }
            std::swap(y0, y1);
        }
    }
    printf("%lld\n", (long long)ans);
    return 0;
}
