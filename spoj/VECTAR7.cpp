#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll modpow(ll a, ll e) {
    ll r = 1 % MOD;
    while (e > 0) { if (e & 1) r = r * a % MOD; a = a * a % MOD; e >>= 1; }
    return r;
}
int main() {
    ll C[60][60] = {};
    for (int i = 0; i < 60; ++i) { C[i][0] = C[i][i] = 1; for (int j = 1; j < i; ++j) C[i][j] = (C[i-1][j-1] + C[i-1][j]) % MOD; }
    int T;
    if (scanf("%d", &T) != 1) return 0;
    string out;
    while (T--) {
        ll A, B;
        scanf("%lld %lld", &A, &B);
        ll ans = 0;
        if ((A == 25 && B <= 23) || (B == 25 && A <= 23)) {
            ll L = (A == 25 ? B : A);
            ans = C[24 + (int)L][24];
        } else if (A >= 24 && B >= 24 && llabs(A - B) == 2) {
            ll L = min(A, B);
            ll d = L - 24;
            ans = C[48][24] * modpow(2, d) % MOD;
        } else ans = 0;
        out += to_string(ans);
        out.push_back('\n');
    }
    fwrite(out.data(), 1, out.size(), stdout);
    return 0;
}
