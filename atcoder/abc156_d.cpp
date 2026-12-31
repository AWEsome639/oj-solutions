#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
long long pw(long long b,long long e){long long r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
long long comb(long long n,long long k){if(k<0||k>n)return 0;k=min(k,n-k);long long num=1,den=1;for(long long i=0;i<k;i++){num=num%MOD*((n-i)%MOD)%MOD;den=den%MOD*((i+1)%MOD)%MOD;}return num%MOD*pw(den,MOD-2)%MOD;}
int main(){long long n,a,b;scanf("%lld %lld %lld",&n,&a,&b);long long ans=(pw(2,n)-1+MOD)%MOD;ans=(ans-comb(n,a)+MOD)%MOD;ans=(ans-comb(n,b)+MOD)%MOD;printf("%lld\n",ans);}
