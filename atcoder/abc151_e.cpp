#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007LL;
long long pw(long long b,long long e){long long r=1;b%=MOD;while(e){if(e&1)r=r*b%MOD;b=b*b%MOD;e>>=1;}return r;}
int main(){
    int n,k; if(scanf("%d %d",&n,&k)!=2) return 0;
    vector<long long> a(n);
    for(int i=0;i<n;i++) scanf("%lld",&a[i]);
    sort(a.begin(),a.end());
    vector<long long> f(n+1),g(n+1);
    f[0]=1; for(int i=1;i<=n;i++) f[i]=f[i-1]*i%MOD;
    g[n]=pw(f[n],MOD-2); for(int i=n;i>=1;i--) g[i-1]=g[i]*i%MOD;
    auto C=[&](int x,int y)->long long{
        if(y<0||y>x||x<0) return 0;
        return f[x]*g[y]%MOD*g[x-y]%MOD;
    };
    long long ans=0;
    for(int i=0;i<n;i++){
        long long asMax=C(i,k-1);
        long long asMin=C(n-1-i,k-1);
        ans=(ans+a[i]%MOD*((asMax-asMin)%MOD+MOD))%MOD;
    }
    printf("%lld\n",ans%MOD);
    return 0;
}
