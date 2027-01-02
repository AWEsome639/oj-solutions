#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
static ll ss[455][455];
int main(){
    int N;
    scanf("%d", &N);
    vector<int> A(N + 1);
    for (int i = 1; i <= N; i++) scanf("%d", &A[i]);
    int B = (int)sqrt((double)N) + 1;
    if (B > 452) B = 452;
    vector<ll> pending(N + 2, 0);
    ll ans = 0;
    for (int i = 1; i <= N; i++) {
        ll cur = pending[i] % MOD;
        for (int k = 1; k <= B; k++) cur += ss[k][i % k];
        cur %= MOD;
        if (i == 1) cur = (cur + 1) % MOD;
        ans = (ans + cur) % MOD;
        if (A[i] <= B) {
            ll &t = ss[A[i]][i % A[i]];
            t = (t + cur) % MOD;
        } else {
            for (long long t = (long long)i + A[i]; t <= N; t += A[i]) pending[t] = (pending[t] + cur) % MOD;
        }
    }
    printf("%lld\n", ans % MOD);
    return 0;
}
