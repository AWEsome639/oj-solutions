#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static const int MAXN = 300000;
static ll fact[MAXN + 1], invfact[MAXN + 1];
static ll modpow(ll a, ll e) {
    ll r = 1;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    fact[0] = 1;
    for (int i = 1; i <= MAXN; ++i) fact[i] = fact[i - 1] * i % MOD;
    invfact[MAXN] = modpow(fact[MAXN], MOD - 2);
    for (int i = MAXN; i > 0; --i) invfact[i - 1] = invfact[i] * i % MOD;
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        int N;
        scanf("%d", &N);
        if (N == 1) { out += "1\n"; continue; }
        int x = N, a = 0, b = 0, c = 0, d = 0;
        while (x % 2 == 0) { x /= 2; ++a; }
        while (x % 3 == 0) { x /= 3; ++b; }
        while (x % 5 == 0) { x /= 5; ++c; }
        while (x % 7 == 0) { x /= 7; ++d; }
        if (x != 1) { out += "0\n"; continue; }
        ll ans = 0;
        for (int n8 = 0; 3 * n8 <= a; ++n8) {
            for (int n9 = 0; 2 * n9 <= b; ++n9) {
                int remA0 = a - 3 * n8;
                int remB0 = b - 2 * n9;
                int max6 = min(remA0, remB0);
                for (int n6 = 0; n6 <= max6; ++n6) {
                    int remA = remA0 - n6;
                    int n3 = remB0 - n6;
                    for (int n4 = 0; 2 * n4 <= remA; ++n4) {
                        int n2 = remA - 2 * n4;
                        long long S = 2LL * n2 + 3LL * n3 + 4LL * n4 + 5LL * c + 6LL * n6 + 7LL * d + 8LL * n8 + 9LL * n9;
                        if (S > N) continue;
                        int k1 = (int)(N - S);
                        int cnt = n2 + n3 + n4 + n6 + n8 + n9 + c + d;
                        int L = k1 + cnt;
                        ll term = fact[L] * invfact[k1] % MOD;
                        term = term * invfact[n2] % MOD;
                        term = term * invfact[n3] % MOD;
                        term = term * invfact[n4] % MOD;
                        term = term * invfact[n6] % MOD;
                        term = term * invfact[n8] % MOD;
                        term = term * invfact[n9] % MOD;
                        term = term * invfact[c] % MOD;
                        term = term * invfact[d] % MOD;
                        ans += term;
                        if (ans >= MOD) ans -= MOD;
                    }
                }
            }
        }
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
