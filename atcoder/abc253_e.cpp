#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 998244353;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int N, M, K;
    if(!(cin>>N>>M>>K)) return 0;
    vector<long long> dp(M+2, 1), pre(M+2, 0), ndp(M+2, 0);
    dp[0] = 0;
    for(int step=2; step<=N; step++){
        pre[0] = 0;
        for(int v=1; v<=M; v++) pre[v] = (pre[v-1] + dp[v]) % MOD;
        long long total = pre[M];
        for(int v=1; v<=M; v++){
            long long bad = 0;
            if(K > 0){
                int lo = max(1, v - K + 1), hi = min(M, v + K - 1);
                if(lo <= hi) bad = (pre[hi] - pre[lo-1] + MOD) % MOD;
            }
            ndp[v] = (total - bad + MOD) % MOD;
        }
        for(int v=1; v<=M; v++) dp[v] = ndp[v];
    }
    long long ans = 0;
    for(int v=1; v<=M; v++) ans = (ans + dp[v]) % MOD;
    cout << ans % MOD << "\n";
    return 0;
}
