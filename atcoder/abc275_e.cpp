#include <bits/stdc++.h>
using namespace std;
const long long MOD = 998244353;
long long pw(long long b,long long e){ long long r=1%MOD; b%=MOD; while(e>0){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }
int main(){
    int N,M,K; cin>>N>>M>>K;
    long long invM = pw(M, MOD-2);
    vector<long long> dp(N+1,0), ndp(N+1,0);
    dp[0]=1;
    long long ans=0;
    for(int step=0; step<K; step++){
        for(int p=0;p<=N;p++) ndp[p]=0;
        for(int p=0;p<N;p++){
            if(dp[p]==0) continue;
            long long base = dp[p]*invM%MOD;
            for(int m=1;m<=M;m++){
                int q=p+m;
                if(q>N) q = 2*N-q;
                ndp[q] = (ndp[q] + base)%MOD;
            }
        }
        ans = (ans + ndp[N])%MOD;
        ndp[N]=0;
        dp.swap(ndp);
    }
    cout << ans%MOD << "\n";
    return 0;
}
