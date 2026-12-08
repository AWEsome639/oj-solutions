// SCOI2016 幸运数字: path max-xor via per-node depth-tagged linear basis on root path + LCA
#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef unsigned long long ull;
const int MAXN = 20005;
const int B = 60;
int n, q;
ull G[MAXN];
vector<int> adj[MAXN];
int par[MAXN], dep[MAXN];
int up[16][MAXN];
static ull bs[MAXN][61];
static int pos[MAXN][61];
int ord[MAXN];

int main() {
    scanf("%d %d", &n, &q);
    for (int i = 1; i <= n; i++) scanf("%llu", &G[i]);
    if (n > 1) for (int i = 0; i < n - 1; i++) {
        int x, y; scanf("%d %d", &x, &y);
        adj[x].push_back(y); adj[y].push_back(x);
    }
    // BFS from root 1
    int qh = 0, qt = 0;
    ord[qt++] = 1; par[1] = 0; dep[1] = 0;
    while (qh < qt) {
        int u = ord[qh++];
        for (size_t i = 0; i < adj[u].size(); i++) {
            int v = adj[u][i];
            if (v == par[u]) continue;
            par[v] = u; dep[v] = dep[u] + 1; up[0][v] = u;
            ord[qt++] = v;
        }
    }
    for (int k = 1; k < 16; k++)
        for (int v = 1; v <= n; v++) up[k][v] = up[k - 1][up[k - 1][v]];
    // bases along root paths
    for (int i = 1; i <= n; i++) for (int b = 0; b <= B; b++) { pos[i][b] = -1; bs[i][b] = 0; }
    for (int oi = 0; oi < n; oi++) {
        int u = ord[oi];
        int p = par[u];
        if (p) for (int b = 0; b <= B; b++) { bs[u][b] = bs[p][b]; pos[u][b] = pos[p][b]; }
        ull x = G[u]; int ps = dep[u];
        for (int b = B; b >= 0; b--) {
            if (!((x >> b) & 1ULL)) continue;
            if (!bs[u][b]) { bs[u][b] = x; pos[u][b] = ps; break; }
            if (ps > pos[u][b]) { swap(ps, pos[u][b]); swap(x, bs[u][b]); }
            x ^= bs[u][b];
        }
    }
    static ull T[61];
    while (q--) {
        int u, v;
        scanf("%d %d", &u, &v);
        int a = u, b = v;
        if (dep[a] < dep[b]) swap(a, b);
        int diff = dep[a] - dep[b];
        for (int k = 15; k >= 0; k--) if ((diff >> k) & 1) a = up[k][a];
        int l;
        if (a == b) l = a;
        else {
            for (int k = 15; k >= 0; k--) if (up[k][a] != up[k][b]) { a = up[k][a]; b = up[k][b]; }
            l = up[0][a];
        }
        int d = dep[l];
        for (int bi = 0; bi <= B; bi++) T[bi] = 0;
        for (int bi = 0; bi <= B; bi++) if (pos[u][bi] > d) T[bi] = bs[u][bi];
        for (int bi = 0; bi <= B; bi++) if (pos[v][bi] > d) {
            ull x = bs[v][bi];
            for (int t = B; t >= 0; t--) {
                if (!((x >> t) & 1ULL)) continue;
                if (!T[t]) { T[t] = x; break; }
                x ^= T[t];
            }
        }
        {   ull x = G[l];
            for (int t = B; t >= 0; t--) {
                if (!((x >> t) & 1ULL)) continue;
                if (!T[t]) { T[t] = x; break; }
                x ^= T[t];
            }
        }
        ull ans = 0;
        for (int bi = B; bi >= 0; bi--) if ((ans ^ T[bi]) > ans) ans ^= T[bi];
        printf("%llu\n", ans);
    }
    return 0;
}
