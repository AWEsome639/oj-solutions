#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
long long pw(long long b,long long e){long long r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){
    long long W,H; if(scanf("%lld %lld",&W,&H)!=2) return 0;
    long long n=W+H-2, k=H-1;
    if(k>n-k) k=n-k;
    long long num=1, den=1;
    for(long long i=1;i<=k;i++){ num=num*((n-k+i)%MOD)%MOD; den=den*(i%MOD)%MOD; }
    printf("%lld\n", num*pw(den,MOD-2)%MOD);
    return 0;
}
