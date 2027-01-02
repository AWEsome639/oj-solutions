#include <cstdio>
#include <vector>
#include <cstring>
using namespace std;

static const int MAXN = 100005;
static const int LOG = 17;

int N, M;
vector<int> adj[MAXN];
int tin[MAXN], tout[MAXN], depth[MAXN], up[MAXN][LOG];
long long basePref[MAXN];
long long val[MAXN];
int timer = 0;

long long bit[MAXN];

void bitAdd(int i, long long v) {
    for (; i <= N; i += i & -i) bit[i] += v;
}

long long bitQuery(int i) {
    long long s = 0;
    for (; i > 0; i -= i & -i) s += bit[i];
    return s;
}

long long pref(int u) {
    return basePref[u] + bitQuery(tin[u]);
}

int lca(int a, int b) {
    if (depth[a] < depth[b]) swap(a, b);
    int diff = depth[a] - depth[b];
    for (int k = 0; k < LOG; ++k) if (diff >> k & 1) a = up[a][k];
    if (a == b) return a;
    for (int k = LOG - 1; k >= 0; --k) {
        if (up[a][k] != up[b][k]) {
            a = up[a][k];
            b = up[b][k];
        }
    }
    return up[a][0];
}

int main() {
    if (scanf("%d", &N) != 1) return 0;
    for (int i = 0; i < N - 1; ++i) {
        int a, b;
        scanf("%d %d", &a, &b);
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    // iterative DFS to avoid stack overflow on deep chains
    vector<int> stk;
    vector<int> it(N + 1, 0);
    memset(up, 0, sizeof(up));
    for (int i = 1; i <= N; ++i) { tin[i] = tout[i] = 0; depth[i] = 0; val[i] = 0; basePref[i] = 0; }

    stk.push_back(1);
    depth[1] = 0;
    basePref[1] = 0;
    while (!stk.empty()) {
        int u = stk.back();
        if (it[u] == 0) {
            tin[u] = ++timer;
        }
        if (it[u] < (int)adj[u].size()) {
            int v = adj[u][it[u]++];
            if (v == up[u][0]) continue;
            up[v][0] = u;
            depth[v] = depth[u] + 1;
            basePref[v] = basePref[u] + val[u];
            for (int k = 1; k < LOG; ++k) up[v][k] = up[up[v][k - 1]][k - 1];
            stk.push_back(v);
        } else {
            tout[u] = timer;
            stk.pop_back();
        }
    }

    if (scanf("%d", &M) != 1) return 0;
    while (M--) {
        char t;
        int x, y;
        scanf(" %c %d %d", &t, &x, &y);
        if (t == 'T') {
            long long ny = y;
            long long delta = ny - val[x];
            if (delta != 0) {
                bitAdd(tin[x], delta);
                bitAdd(tout[x] + 1, -delta);
            }
            val[x] = ny;
        } else {
            int w = y;
            if (x == w) { printf("0\n"); continue; }
            int c = lca(x, w);
            long long ps = pref(x) + pref(w) - 2 * pref(c) + val[c];
            long long ans = ps - val[x] - val[w];
            printf("%lld\n", ans);
        }
    }
    return 0;
}
