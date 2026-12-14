#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll NEG = -(1LL << 60);

int S;
vector<vector<ll>> mul(const vector<vector<ll>> &A, const vector<vector<ll>> &B) {
    vector<vector<ll>> C(S, vector<ll>(S, NEG));
    for (int i = 0; i < S; ++i)
        for (int k = 0; k < S; ++k) {
            if (A[i][k] == NEG) continue;
            for (int j = 0; j < S; ++j) {
                if (B[k][j] == NEG) continue;
                C[i][j] = max(C[i][j], A[i][k] + B[k][j]);
            }
        }
    return C;
}

vector<ll> vmul(const vector<ll> &v, const vector<vector<ll>> &M) {
    vector<ll> res(S, NEG);
    for (int i = 0; i < S; ++i) {
        if (v[i] == NEG) continue;
        for (int j = 0; j < S; ++j) {
            if (M[i][j] == NEG) continue;
            res[j] = max(res[j], v[i] + M[i][j]);
        }
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m, k;
    ll T;
    cin >> n >> m >> T >> k;
    vector<ll> c(n + 1);
    for (int i = 1; i <= n; ++i) cin >> c[i];

    S = 5 * n;
    vector<vector<ll>> A(S, vector<ll>(S, NEG));
    auto stand = [&](int u) { return u - 1; };
    auto trans = [&](int v, int r) { return n + 4 * (v - 1) + (r - 1); };

    for (int i = 0; i < m; ++i) {
        int u, v, w;
        cin >> u >> v >> w;
        if (w == 1) {
            A[stand(u)][stand(v)] = max(A[stand(u)][stand(v)], c[v]);
        } else {
            A[stand(u)][trans(v, w - 1)] = max(A[stand(u)][trans(v, w - 1)], 0LL);
        }
    }
    for (int v = 1; v <= n; ++v) {
        for (int r = 2; r <= 4; ++r)
            A[trans(v, r)][trans(v, r - 1)] = 0;
        A[trans(v, 1)][stand(v)] = c[v];
    }

    vector<vector<vector<ll>>> pw(30);
    pw[0] = A;
    for (int b = 1; b < 30; ++b) pw[b] = mul(pw[b - 1], pw[b - 1]);

    vector<tuple<ll,int,ll>> fest(k);
    for (int i = 0; i < k; ++i) {
        ll t, y; int x;
        cin >> t >> x >> y;
        fest[i] = {t, x, y};
    }
    sort(fest.begin(), fest.end());

    vector<ll> dp(S, NEG);
    dp[stand(1)] = c[1];
    ll cur = 0;

    auto advance = [&](ll d) {
        for (int b = 0; b < 30; ++b)
            if ((d >> b) & 1) dp = vmul(dp, pw[b]);
    };

    for (auto &f : fest) {
        ll t = get<0>(f); int x = get<1>(f); ll y = get<2>(f);
        advance(t - cur);
        if (dp[stand(x)] != NEG) dp[stand(x)] += y;
        cur = t;
    }
    advance(T - cur);

    if (dp[stand(1)] == NEG) cout << -1 << '\n';
    else cout << dp[stand(1)] << '\n';
    return 0;
}
// Time: O((5n)^3 log T + k(5n)^2), Memory: O((5n)^2 log T)
