#include <bits/stdc++.h>
static const long long MOD=1000000007LL;
static long long mpow(long long b,long long e){long long r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){
    long long n,k;
    if(scanf("%lld %lld",&n,&k)!=2) return 0;
    int N=(int)n;
    int lim=2*N+10;
    std::vector<long long> fact(lim), inv_fact(lim);
    fact[0]=1;
    for(int i=1;i<lim;i++) fact[i]=fact[i-1]*i%MOD;
    inv_fact[lim-1]=mpow(fact[lim-1],MOD-2);
    for(int i=lim-2;i>=0;i--) inv_fact[i]=inv_fact[i+1]*(i+1)%MOD;
    auto C=[&](int a,int b)->long long{
        if(b<0||b>a||a<0) return 0;
        return fact[a]*inv_fact[b]%MOD*inv_fact[a-b]%MOD;
    };
    if(k==0){ printf("1\n"); return 0; }
    long long ans=0;
    int m=(int)std::min<long long>(k, n-1);
    for(int i=0;i<=m;i++){
        ans=(ans+C(N,i)*C(N-1,i))%MOD;
    }
    printf("%lld\n",ans);
    return 0;
}
