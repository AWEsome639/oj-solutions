#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const int MOD = 998244353;
static const int INV512 = 950816687; // placeholder? compute below
static ll modpow(ll a, ll e) {
    ll r = 1;
    while (e) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
static ll Cbin[9][9];
static ll moment[9][9];

int main() {
    int n;
    if (scanf("%d", &n) != 1) return 0;
    for (int i = 0; i < 9; i++) { Cbin[i][0] = Cbin[i][i] = 1; for (int j = 1; j < i; j++) Cbin[i][j] = (Cbin[i-1][j-1] + Cbin[i-1][j]) % MOD; }
    ll inv512 = modpow(512, MOD - 2);
    memset(moment, 0, sizeof(moment));
    ll ans = 0;
    string out; out.reserve((size_t)n * 12);
    char buf[32];
    auto updateMoment = [&](ll x, ll y, int sign) {
        ll px[9], py[9];
        px[0] = 1; py[0] = 1;
        ll xm = x % MOD, ym = y % MOD;
        for (int i = 1; i <= 8; i++) { px[i] = px[i-1] * xm % MOD; py[i] = py[i-1] * ym % MOD; }
        for (int i = 0; i <= 8; i++) {
            for (int j = 0; i + j <= 8; j++) {
                ll term = px[i] * py[j] % MOD;
                if (sign > 0) { moment[i][j] += term; if (moment[i][j] >= MOD) moment[i][j] -= MOD; }
                else { moment[i][j] -= term; if (moment[i][j] < 0) moment[i][j] += MOD; }
            }
        }
    };
    auto contribution = [&](ll x0, ll y0) -> ll {
        ll nx = (MOD - x0 % MOD) % MOD, ny = (MOD - y0 % MOD) % MOD;
        ll px[9], py[9];
        px[0] = 1; py[0] = 1;
        for (int i = 1; i <= 8; i++) { px[i] = px[i-1] * nx % MOD; py[i] = py[i-1] * ny % MOD; }
        ll S[9];
        for (int k = 0; k <= 8; k++) {
            ll sum = 0;
            for (int a = 0; a <= k; a++) {
                ll c1 = Cbin[k][a] * px[k - a] % MOD;
                for (int b = 0; b <= 8 - k; b++) {
                    ll term = c1 * Cbin[8 - k][b] % MOD * py[8 - k - b] % MOD * moment[a][b] % MOD;
                    sum += term;
                    if (sum >= MOD) sum -= MOD;
                }
            }
            S[k] = sum;
        }
        ll ordered = 0;
        for (int k = 0; k <= 8; k++) {
            ll term = Cbin[8][k] * S[k] % MOD * S[8 - k] % MOD;
            if (k & 1) { ordered -= term; if (ordered < 0) ordered += MOD; }
            else { ordered += term; if (ordered >= MOD) ordered -= MOD; }
        }
        return ordered * inv512 % MOD;
    };
    for (int i = 0; i < n; i++) {
        int t; ll x, y;
        scanf("%d %lld %lld", &t, &x, &y);
        ll c;
        if (t == 1) {
            c = contribution(x, y);
            ans += c; if (ans >= MOD) ans -= MOD;
            updateMoment(x, y, +1);
        } else {
            updateMoment(x, y, -1);
            c = contribution(x, y);
            ans -= c; if (ans < 0) ans += MOD;
        }
        int len = snprintf(buf, sizeof(buf), "%lld\n", ans);
        out.append(buf, len);
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
