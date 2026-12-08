// UOJ #345. 【清华集训2017】榕树之心
// 标准 IO（题面无 quiz / 无提交文件 / 无 xxx.h+grader.cpp）=> 允许 main
// 做法：把 1->x 路径缩成一个点后，判「路径外的结点能否两两配成互不为祖先的对」。
//   f[u] = u 子树内自行抵消后最少剩余点数（含 u 本身；u 在自己的子树内不可被配对）
//   f[u] = 1 + max( (sz[u]-1)%2 , max_{v 是 u 的儿子} ( f[v] + sz[v] - (sz[u]-1) ) )
//   对每个 x：N = n-1-dep[x]；x 可行 <=> N 为偶 且 所有「挂在 1..x 路径上的子树根 c」
//             满足 f[c] + sz[c] <= N
//   O(n) 每棵树，迭代 DFS 防深链爆栈。
#include <cstdio>
#include <vector>
#include <algorithm>

typedef long long ll;

static std::vector<int> adj[100005];
static int par[100005], dep[100005], ord[100005];
static int sz[100005], fu[100005];
static ll mx1[100005], mx2[100005];
static int arg1[100005];
static ll Blift[100005];

int main() {
    int W, T;
    if (scanf("%d %d", &W, &T) != 2) return 0;
    const ll NEG = -(1LL << 60);
    for (int tc = 0; tc < T; ++tc) {
        int n;
        if (scanf("%d", &n) != 1) return 0;
        for (int i = 0; i < n; ++i) adj[i].clear();
        for (int i = 0; i < n - 1; ++i) {
            int a, b;
            scanf("%d %d", &a, &b);
            --a; --b;
            adj[a].push_back(b);
            adj[b].push_back(a);
        }
        int oc = 0;
        ord[oc++] = 0; par[0] = -1; dep[0] = 0;
        for (int i = 0; i < oc; ++i) {
            int u = ord[i];
            for (size_t k = 0; k < adj[u].size(); ++k) {
                int v = adj[u][k];
                if (v == par[u]) continue;
                par[v] = u; dep[v] = dep[u] + 1; ord[oc++] = v;
            }
        }
        for (int i = 0; i < n; ++i) sz[i] = 1;
        for (int i = oc - 1; i >= 1; --i) sz[par[ord[i]]] += sz[ord[i]];
        for (int i = oc - 1; i >= 0; --i) {
            int u = ord[i];
            int s = sz[u] - 1;
            ll best = s & 1;
            for (size_t k = 0; k < adj[u].size(); ++k) {
                int v = adj[u][k];
                if (par[v] != u) continue;
                best = std::max(best, (ll)fu[v] + sz[v] - s);
            }
            fu[u] = (int)(1 + best);
        }
        for (int u = 0; u < n; ++u) { mx1[u] = mx2[u] = NEG; arg1[u] = -1; }
        for (int i = oc - 1; i >= 0; --i) {
            int u = ord[i];
            for (size_t k = 0; k < adj[u].size(); ++k) {
                int v = adj[u][k];
                if (par[v] != u) continue;
                ll g = (ll)fu[v] + sz[v];
                if (g > mx1[u]) { mx2[u] = mx1[u]; mx1[u] = g; arg1[u] = v; }
                else if (g > mx2[u]) mx2[u] = g;
            }
        }
        std::vector<char> out(n + 1, '0');
        out[n] = '\0';
        Blift[0] = NEG;
        for (int i = 0; i < oc; ++i) {
            int u = ord[i];
            ll hang;
            if (u == 0) hang = mx1[u];
            else {
                int p = par[u];
                ll excl = (arg1[p] == u) ? mx2[p] : mx1[p];
                Blift[u] = std::max(Blift[p], excl);
                hang = std::max(Blift[u], mx1[u]);
            }
            ll N = (ll)(n - 1 - dep[u]);
            if (((N & 1) == 0) && hang <= N) out[u] = '1';
        }
        if (W == 3) printf("%c\n", out[0]);
        else printf("%s\n", &out[0]);
    }
    return 0;
}
