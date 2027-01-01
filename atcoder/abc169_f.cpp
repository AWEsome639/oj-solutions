#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353;

int main(){
    int N, S;
    if(scanf("%d %d", &N, &S)!=2) return 0;
    vector<long long> dp(S + 1, 0);
    dp[0] = 1;
    for(int i = 0; i < N; i++){
        int a; scanf("%d", &a);
        for(int s = S; s >= 0; s--){
            dp[s] = dp[s] * 2 % MOD;
            if(s >= a) dp[s] = (dp[s] + dp[s - a]) % MOD;
        }
    }
    printf("%lld\n", dp[S] % MOD);
    return 0;
}
