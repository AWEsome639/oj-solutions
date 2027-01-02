#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=998244353;
int main(){
    int Q,K; if(scanf("%d %d",&Q,&K)!=2) return 0;
    vector<ll> dp(K+1,0); dp[0]=1;
    char op[8]; int x;
    for(int qi=0;qi<Q;qi++){
        scanf("%s %d",op,&x);
        if(op[0]=='+'){
            for(int i=K;i>=x;i--){ dp[i]+=dp[i-x]; if(dp[i]>=MOD) dp[i]-=MOD; }
        } else {
            for(int i=x;i<=K;i++){ dp[i]-=dp[i-x]; if(dp[i]<0) dp[i]+=MOD; }
        }
        printf("%lld\n",dp[K]%MOD);
    }
    return 0;
}
