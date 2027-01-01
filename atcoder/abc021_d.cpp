#include <bits/stdc++.h>
using namespace std;
static const long long MOD = 1000000007LL;
long long pw(long long a, long long e){long long r=1;while(e>0){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}
int main(){
    long long n,k; if(!(cin>>n>>k)) return 0;
    long long m=n+k;                       // (n+k-1)! needs up to n+k-1
    vector<long long> f(m+1),g(m+1);
    f[0]=1; for(long long i=1;i<=m;i++) f[i]=f[i-1]*i%MOD;
    g[m]=pw(f[m],MOD-2); for(long long i=m;i>=1;i--) g[i-1]=g[i]*i%MOD;
    // C(n+k-1, k)
    long long ans=f[n+k-1]*g[k]%MOD*g[(n+k-1)-k]%MOD;
    cout<<ans<<"\n";
    return 0;
}
