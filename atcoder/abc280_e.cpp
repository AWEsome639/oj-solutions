#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
long long dp[200005];
long long pw(long long a,long long e){long long r=1%MOD;a%=MOD;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){
    int N; long long P; scanf("%d %lld",&N,&P);
    long long inv100=pw(100,MOD-2);
    long long p=P%MOD*inv100%MOD;
    long long q=(100-P)%MOD*inv100%MOD;
    dp[0]=0;
    for(int i=1;i<=N;i++){
        long long a=dp[i-2>=0?i-2:0];
        dp[i]=(1+p*a+q*dp[i-1])%MOD;
    }
    printf("%lld\n",dp[N]);
    return 0;
}
