#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
int main(){
    long long N; unsigned long long M;
    if(scanf("%lld %llu",&N,&M)!=2) return 0;
    if(N>60){ printf("0\n"); return 0; }
    vector<long long> dp(N+1,0); dp[0]=1;
    unsigned long long p2=1;
    for(int len=1;len<=60;len++){
        unsigned long long lo=p2, hi=p2*2-1;
        if(hi>M) hi=M;
        long long cnt=0;
        if(hi>=lo) cnt=(long long)((hi-lo+1)%MOD);
        if(cnt>0){
            for(int k=min<long long>(N,len); k>=1; k--){
                dp[k]=(dp[k]+dp[k-1]*cnt)%MOD;
            }
        }
        if(lo>M) break;
        p2*=2;
    }
    printf("%lld\n",dp[N]);
    return 0;
}
