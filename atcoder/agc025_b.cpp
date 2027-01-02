#include <bits/stdc++.h>
using namespace std;
static const long long MOD=998244353LL;
long long pw(long long a,long long e){long long r=1;while(e>0){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){
    long long N,A,B,K;
    if(!(cin>>N>>A>>B>>K)) return 0;
    vector<long long> f(N+1),g(N+1);
    f[0]=1; for(long long i=1;i<=N;i++) f[i]=f[i-1]*i%MOD;
    g[N]=pw(f[N],MOD-2); for(long long i=N;i>=1;i--) g[i-1]=g[i]*i%MOD;
    auto comb=[&](long long n,long long k)->long long{
        if(k<0||k>n) return 0;
        return f[n]*g[k]%MOD*g[n-k]%MOD;
    };
    long long ans=0;
    for(long long x=0;x<=N;x++){
        long long rest=K-x*A;
        if(rest<0) break;
        if(rest%B!=0) continue;
        long long y=rest/B;
        if(y>N) continue;
        ans=(ans+comb(N,x)*comb(N,y))%MOD;
    }
    cout<<ans%MOD<<"\n";
    return 0;
}
