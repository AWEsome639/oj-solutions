#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int main(){
    int N,K; if(scanf("%d %d",&N,&K)!=2) return 1;
    vector<int> L(K),R(K);
    for(int i=0;i<K;i++) scanf("%d %d",&L[i],&R[i]);
    vector<long long> dp(N+1,0), pref(N+1,0);
    dp[1]=1; pref[1]=1;
    for(int i=2;i<=N;i++){
        long long s=0;
        for(int k=0;k<K;k++){
            int lo=i-R[k], hi=i-L[k];
            if(hi<1) continue;
            lo=max(lo,1);
            s += pref[hi] - (lo-1>=1?pref[lo-1]:0);
        }
        dp[i]=((s%MOD)+MOD)%MOD;
        pref[i]=(pref[i-1]+dp[i])%MOD;
    }
    printf("%lld\n",dp[N]%MOD);
    return 0;
}
