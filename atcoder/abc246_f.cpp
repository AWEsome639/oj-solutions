#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
int main(){
    int N;
    ll L;
    scanf("%d %lld", &N, &L);
    char buf[64];
    vector<int> mask(N, 0);
    for (int i = 0; i < N; i++) {
        scanf("%s", buf);
        for (char *p = buf; *p; p++) mask[i] |= 1 << (*p - 'a');
    }
    ll p[27];
    for (int k = 0; k <= 26; k++) p[k] = pw(k, L);
    int full = 1 << N;
    vector<int> inter(full, (1 << 26) - 1);
    ll ans = 0;
    for (int m = 1; m < full; m++) {
        int lb = m & (-m);
        int idx = __builtin_ctz(lb);
        inter[m] = inter[m ^ lb] & mask[idx];
        int c = __builtin_popcount((unsigned)inter[m]);
        ll term = p[c];
        if (__builtin_popcount((unsigned)m) & 1) ans = (ans + term) % MOD;
        else ans = (ans - term % MOD + MOD) % MOD;
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
