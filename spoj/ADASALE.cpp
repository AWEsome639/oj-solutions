#include <cstdio>
#include <cstring>
typedef long long ll;
static const ll NEG = -(ll)1e18;
static ll P[3005], L[3005], S[3005], dp[3005], nd[3005];

int main(){
    int N, K, MOD;
    while(scanf("%d %d %d", &N, &K, &MOD) == 3){
        for(int i = 0; i < N; i++) scanf("%lld", &L[i]);
        for(int i = 0; i < N; i++) scanf("%lld", &P[i]);
        for(int j = 0; j <= K; j++) dp[j] = NEG;
        dp[0] = 0;
        for(int c = 1; c <= N; c++){
            /* S[m] = sum_{i=1..m} (P[c-1] * i * c) % MOD : money to go 0 -> m items */
            ll p = P[c-1] % MOD;
            S[0] = 0;
            for(int i = 1; i <= K; i++){
                S[i] = S[i-1] + (p * (ll)i % MOD) * (ll)c % MOD;
            }
            ll best = NEG;
            for(int j = 0; j <= K; j++){
                if(dp[j] == NEG) continue;
                ll v = dp[j] + S[j];
                if(v > best) best = v;
            }
            for(int j = 0; j <= K; j++) nd[j] = dp[j];       /* skip this city */
            if(best != NEG){
                for(int j = 0; j <= K; j++){
                    ll v = best - S[j] - L[c-1];
                    if(v > nd[j]) nd[j] = v;
                }
            }
            for(int j = 0; j <= K; j++) dp[j] = nd[j];
        }
        ll ans = NEG;
        for(int j = 0; j <= K; j++) if(dp[j] > ans) ans = dp[j];
        printf("%lld\n", ans);
    }
    return 0;
}
