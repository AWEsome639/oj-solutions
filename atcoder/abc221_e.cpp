#include <bits/stdc++.h>
using namespace std;
const long long MOD=998244353LL;
struct BIT{
    int n; vector<long long> t;
    void init(int n_){ n=n_; t.assign(n+1,0); }
    void add(int i,long long v){ for(i++;i<=n;i+=i&-i){ t[i]=(t[i]+v)%MOD; } }
    long long sum(int i){ long long r=0; for(i++;i>0;i-=i&-i) r=(r+t[i])%MOD; return r; } // [0,i]
};
int main(){
    int N; if(scanf("%d",&N)!=1) return 0;
    vector<long long> A(N);
    for(auto &x:A) scanf("%lld",&x);
    vector<long long> vals=A; sort(vals.begin(),vals.end()); vals.erase(unique(vals.begin(),vals.end()),vals.end());
    int M=(int)vals.size();
    vector<long long> pw(N+1); pw[0]=1;
    for(int i=1;i<=N;i++) pw[i]=pw[i-1]*2%MOD;
    long long inv2=(MOD+1)/2;
    vector<long long> iw(N+1); iw[0]=1;
    for(int i=1;i<=N;i++) iw[i]=iw[i-1]*inv2%MOD;
    BIT bit; bit.init(M);
    long long ans=0;
    for(int j=0;j<N;j++){
        int p=(int)(lower_bound(vals.begin(),vals.end(),A[j])-vals.begin());
        long long s=bit.sum(p);
        if(j>=1) ans=(ans+pw[j-1]*s)%MOD;
        bit.add(p,iw[j]);
    }
    printf("%lld\n",ans%MOD);
    return 0;
}
