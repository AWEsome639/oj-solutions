#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
const ll MOD = 999999937LL;
static int par[1000005];
static int sz[1000005];
static char seen[1000005];
int find(int x) { while (par[x] != x) { par[x] = par[par[x]]; x = par[x]; } return x; }
ll pw(ll b, ll e) { ll r = 1; b %= MOD; while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; } return r; }
int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;
    while (T--) {
        int C, R;
        scanf("%d %d", &C, &R);
        vector<int> used;
        for (int i = 1; i <= C; i++) { par[i] = i; sz[i] = 1; seen[i] = 0; }
        for (int i = 0; i < R; i++) {
            int a, b; scanf("%d %d", &a, &b);
            if (!seen[a]) { seen[a] = 1; used.push_back(a); }
            if (!seen[b]) { seen[b] = 1; used.push_back(b); }
            int ra = find(a), rb = find(b);
            if (ra != rb) { if (sz[ra] < sz[rb]) { int t = ra; ra = rb; rb = t; } par[rb] = ra; sz[ra] += sz[rb]; }
        }
        int k = C - (int)used.size();
        ll prod = 1;
        for (int u : used) { int ru = find(u); if (ru == u) { k++; prod = prod * (ll)sz[u] % MOD; } }
        ll ans;
        if (k <= 1) ans = 1 % MOD;
        else ans = pw((ll)C, (ll)k - 2) * prod % MOD;
        printf("%lld\n", ans);
    }
    return 0;
}
