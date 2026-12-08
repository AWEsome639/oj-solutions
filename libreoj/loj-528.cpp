#include <cstdio>
#include <vector>
#include <cmath>
#include <algorithm>
using namespace std;
typedef long long ll;
static const ll MOD = 998244353;

int main(){
    ll N, M;
    scanf("%lld %lld", &N, &M);
    ll L = min(N, M);
    ll K = (ll)sqrtl((long double)L);
    while((K+1) * (K+1) <= L) K++;
    while(K * K > L) K--;
    vector<int> mu(K + 1), primes;
    vector<bool> comp(K + 1, false);
    mu[1] = 1;
    for(ll i = 2; i <= K; i++){
        if(!comp[i]){ primes.push_back((int)i); mu[i] = -1; }
        for(int pr : primes){
            if((ll)i * pr > K) break;
            comp[i * pr] = true;
            if(i % pr == 0){ mu[i * pr] = 0; break; }
            mu[i * pr] = -mu[i];
        }
    }
    long long ans = 0;
    for(ll d = 1; d <= K; d++){
        if(mu[d] == 0) continue;
        ll dd = d * d;
        ll a = N / dd, b = M / dd;
        ll term = (a % MOD) * (b % MOD) % MOD;
        if(mu[d] == 1) ans += term;
        else ans -= term;
        ans %= MOD;
    }
    ans %= MOD; if(ans < 0) ans += MOD;
    printf("%lld\n", ans);
    return 0;
}
