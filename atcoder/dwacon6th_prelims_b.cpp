#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 1000000007;
ll pw(ll b, ll e) {
    ll r = 1; b %= MOD;
    while (e > 0) { if (e & 1) r = r * b % MOD; b = b * b % MOD; e >>= 1; }
    return r;
}
int main(){
    int N;
    scanf("%d", &N);
    vector<ll> x(N);
    for (int i = 0; i < N; i++) scanf("%lld", &x[i]);
    ll fact = 1;
    for (int i = 2; i <= N - 1; i++) fact = fact * i % MOD;
    ll H = 1, sum = 0;
    for (int i = 1; i <= N - 1; i++) {
        if (i > 1) H = (H + pw(i, MOD - 2)) % MOD;
        ll g = ((x[i] - x[i - 1]) % MOD + MOD) % MOD;
        sum = (sum + g % MOD * H) % MOD;
    }
    printf("%lld\n", sum * fact % MOD);
    return 0;
}
