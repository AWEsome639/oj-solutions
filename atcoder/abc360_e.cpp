#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353;
long long pw(long long a,long long e){long long r=1%MOD;a%=MOD;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){
    long long N,K; scanf("%lld %lld",&N,&K);
    long long inv=pw(N%MOD,MOD-2);
    long long a=((N%MOD-2+MOD)%MOD)*inv%MOD;
    long long b=((N+1)%MOD)*inv%MOD;
    long long E=1;
    for(long long i=0;i<K;i++) E=(a*E+b)%MOD;
    printf("%lld\n",E);
    return 0;
}
