#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
long long pw(long long a,long long e){long long r=1%MOD;a%=MOD;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){
    long long N,M; scanf("%lld %lld",&N,&M);
    long long base=pw(M-1,N);
    long long add=((M-1)%MOD)*((N%2)?-1:1)%MOD;
    long long ans=((base+add)%MOD+MOD)%MOD;
    printf("%lld\n",ans);
    return 0;
}
