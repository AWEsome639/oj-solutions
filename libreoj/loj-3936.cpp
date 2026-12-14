#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const ll BIG = (ll)1e18;

int N;
vector<int> sub;
vector<vector<pair<int, int>>> adj;
vector<ll> X;

inline void ckmin(ll &a, ll b) { if (b < a) a = b; }

array<array<ll, 2>, 2> dp(int x, int p) {
    array<array<ll, 2>, 2> ret;
    ret[0][1] = BIG;
    ret[1][1] = X[x];
    ret[1][0] = 2 * X[x];
    for (auto &e : adj[x]) {
        int y = e.first, w = e.second;
        if (y == p) continue;
        auto cret = dp(y, x);
        array<array<ll, 2>, 2> nret;
        for (int i = 0; i < 2; i++)
            for (int j = 0; j < 2; j++) nret[i][j] = BIG;
        for (int a = 0; a < 2; a++)
        for (int b = 0; b < 2; b++)
        for (int c = 0; c < 2; c++)
        for (int d = 0; d < 2; d++) {
            if (d) {
                ckmin(nret[a | c][b ^ d], ret[a][b] + cret[c][d] + w);
            } else {
                if (c) ckmin(nret[a][b ^ d], ret[a][b] + cret[c][d]);
                ckmin(nret[a | c][b ^ d], ret[a][b] + cret[c][d] + 2LL * w);
            }
        }
        ret = nret;
    }
    return ret;
}

int main() {
    scanf("%d", &N);
    vector<int> p(N);
    for (int i = 1; i < N; i++) {
        scanf("%d", &p[i]);
        p[i]--;
    }
    sub.assign(N, 1);
    for (int i = N - 1; i >= 1; i--) sub[p[i]] += sub[i];
    adj.resize(N);
    for (int i = 1; i < N; i++) {
        int w = sub[p[i]] - sub[i];
        adj[i].push_back({p[i], w});
        adj[p[i]].push_back({i, w});
    }
    X.assign(N, 0);
    for (int i = 0; i < N; i++) X[i] = sub[i];
    auto ans = dp(0, -1);
    printf("%lld\n", ans[1][0]);
    return 0;
}
// Time: O(N), Memory: O(N)
