#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
long long dp[1000005];
int main(){
    int N,L; if(scanf("%d %d",&N,&L)!=2)return 0;
    dp[0]=1;
    for(int i=1;i<=N;i++){
        long long v=dp[i-1];
        if(i>=L)v=(v+dp[i-L])%MOD;
        dp[i]=v%MOD;
    }
    printf("%lld\n",dp[N]%MOD);
    return 0;
}
