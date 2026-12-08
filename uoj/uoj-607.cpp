// UOJ #607 【UR #20】跳蚤电话
// 反向考虑：安装过程的反过程 = 每次删除一个"当前树上的叶子或 2 度点"(1 号点不删)；
// 删叶子 = 正过程中的操作二(挂新叶子)，删 2 度点并把两侧连起来 = 正过程中的操作一(插点细分)。
// 对一棵固定的树，删点顺序合法 <=> 对每个 v != 1，v 的"父方向"始终有 1 号点存活，
// 故只需 当前度数 <= 2 <=> v 至多有一个儿子子树中还含有比 v 更晚删除的点。
// 即：v 必须在除至多一个儿子子树以外的所有儿子子树删空之后才被删。
// 树形 DP：g[v] = 子树 v 内(含 v，且 v != 1 的条件也算上)的合法相对顺序数。
// g[v] = (prod g[c]) * multinomial(S; n_c) * (1 + sum_c n_c/(S-n_c+1))，S = sum n_c。
#include <cstdio>
#include <vector>

typedef long long ll;
const int MOD = 998244353;
const int MAXN = 100005;

int n;
std::vector<int> adj[MAXN];
int par[MAXN], sz[MAXN], order[MAXN];
int f[MAXN];          // g[v]
ll fact[MAXN], invfact[MAXN], invnum[MAXN];

ll pw(ll b, ll e) {
    ll r = 1;
    b %= MOD;
    while (e > 0) {
        if (e & 1) r = r * b % MOD;
        b = b * b % MOD;
        e >>= 1;
    }
    return r;
}

int main() {
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < n - 1; i++) {
        int u, v;
        if (scanf("%d%d", &u, &v) != 2) return 0;
        adj[u].push_back(v);
        adj[v].push_back(u);
    }
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i - 1] * i % MOD;
    invfact[n] = pw(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i - 1] = invfact[i] * i % MOD;
    for (int i = 1; i <= n; i++) invnum[i] = fact[i - 1] * invfact[i] % MOD;

    // 以 1 为根，迭代 BFS 求父亲与访问序
    order[0] = 1;
    par[1] = 0;
    int head = 0, tail = 1;
    while (head < tail) {
        int u = order[head++];
        for (size_t i = 0; i < adj[u].size(); i++) {
            int w = adj[u][i];
            if (w == par[u]) continue;
            par[w] = u;
            order[tail++] = w;
        }
    }

    for (int i = tail - 1; i >= 0; i--) {
        int v = order[i];
        ll prod = 1, S = 0, br = 1;
        for (size_t j = 0; j < adj[v].size(); j++) {
            int c = adj[v][j];
            if (par[c] != v) continue;   // 只处理儿子
            prod = prod * f[c] % MOD;
            S += sz[c];
        }
        ll multi = fact[S];              // S! / prod n_c!
        for (size_t j = 0; j < adj[v].size(); j++) {
            int c = adj[v][j];
            if (par[c] != v) continue;
            multi = multi * invfact[sz[c]] % MOD;
            // 允许"唯一一个更晚的儿子子树"为该儿子，长度 n_c = sz[c]
            br = (br + (ll)sz[c] % MOD * invnum[(int)(S - sz[c] + 1)]) % MOD;
        }
        if (v != 1) {
            f[v] = (int)(prod * multi % MOD * br % MOD);
        } else {
            // 根从不删除，不受条件约束：只把儿子子树交错起来
            f[v] = (int)(prod * multi % MOD);
        }
        sz[v] = (int)S + 1;
    }
    printf("%d\n", f[1]);
    return 0;
}
