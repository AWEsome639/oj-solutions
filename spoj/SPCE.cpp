#include <bits/stdc++.h>
using namespace std;

const long long MOD = 1000000007LL;

static int par[100005];
static int sz[100005];

static int find(int x) {
    while (par[x] != x) {
        par[x] = par[par[x]];
        x = par[x];
    }
    return x;
}

static long long modpow(long long a, long long b) {
    long long r = 1;
    a %= MOD;
    while (b > 0) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}

int main() {
    int T;
    if (scanf("%d", &T) != 1) return 0;

    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);

        for (int i = 1; i <= n; ++i) {
            par[i] = i;
            sz[i] = 1;
        }

        for (int i = 0; i < m; ++i) {
            int u, v;
            scanf("%d %d", &u, &v);
            int a = find(u);
            int b = find(v);
            if (a != b) {
                if (sz[a] < sz[b]) swap(a, b);
                par[b] = a;
                sz[a] += sz[b];
            }
        }

        vector<int> comp;
        for (int i = 1; i <= n; ++i) {
            if (find(i) == i) comp.push_back(sz[i]);
        }

        int k = (int)comp.size();

        /* already connected */
        if (k == 1) {
            printf("-1\n");
            continue;
        }

        long long prod = 1;
        for (int i = 0; i < k; ++i) {
            prod = prod * comp[i] % MOD;
        }

        /* generalized Cayley: n^(k-2) * product of component sizes */
        long long ans = prod * modpow(n, k - 2) % MOD;
        printf("%lld\n", ans);
    }

    return 0;
}
