#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll modpow(ll a, ll e, ll mod) {
    ll r = 1;
    a %= mod;
    while (e > 0) {
        if (e & 1) r = r * a % mod;
        a = a * a % mod;
        e >>= 1;
    }
    return r;
}
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int Sr, Sb, Sg, m;
    ll P;
    if (!(cin >> Sr >> Sb >> Sg >> m >> P)) return 0;
    int n = Sr + Sb + Sg;
    vector<vector<int>> perms(m, vector<int>(n + 1));
    for (int t = 0; t < m; t++) {
        for (int i = 1; i <= n; i++) cin >> perms[t][i];
    }
    auto countFixed = [&](const vector<int> &perm, bool identity) -> ll {
        vector<int> cyc;
        if (identity) {
            cyc.assign(n, 1);
        } else {
            vector<char> vis(n + 1, 0);
            for (int i = 1; i <= n; i++) {
                if (vis[i]) continue;
                int len = 0, u = i;
                while (!vis[u]) {
                    vis[u] = 1;
                    u = perm[u];
                    len++;
                    if (u < 1 || u > n) break;
                }
                cyc.push_back(len);
            }
        }
        vector<vector<ll>> dp(Sr + 1, vector<ll>(Sb + 1, 0));
        dp[0][0] = 1;
        int processed = 0;
        for (int len : cyc) {
            vector<vector<ll>> ndp(Sr + 1, vector<ll>(Sb + 1, 0));
            for (int r = 0; r <= Sr; r++) {
                for (int b = 0; b <= Sb; b++) {
                    ll val = dp[r][b];
                    if (!val) continue;
                    int g = processed - r - b;
                    if (r + len <= Sr) ndp[r + len][b] = (ndp[r + len][b] + val) % P;
                    if (b + len <= Sb) ndp[r][b + len] = (ndp[r][b + len] + val) % P;
                    if (g + len <= Sg) ndp[r][b] = (ndp[r][b] + val) % P;
                }
            }
            dp.swap(ndp);
            processed += len;
        }
        return dp[Sr][Sb] % P;
    };
    ll total = countFixed({}, true);
    for (int t = 0; t < m; t++) {
        total = (total + countFixed(perms[t], false)) % P;
    }
    ll inv = modpow(m + 1, P - 2, P);
    ll ans = total * inv % P;
    cout << ans << "\n";
    return 0;
}
