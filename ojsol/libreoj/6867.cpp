#include <bits/stdc++.h>
using namespace std;
static const long long MOD=998244353, G=3;

long long pw(long long a,long long e){long long r=1;a%=MOD;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}

void ntt(vector<int>& a,bool invert){
    int n=a.size();
    for(int i=1,j=0;i<n;i++){
        int bit=n>>1;
        for(;j&bit;bit>>=1) j^=bit;
        j^=bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2;len<=n;len<<=1){
        long long wlen=pw(G,(MOD-1)/len);
        if(invert) wlen=pw(wlen,MOD-2);
        for(int i=0;i<n;i+=len){
            long long w=1;
            for(int j=0;j<len/2;j++){
                int u=a[i+j], v=(int)(a[i+j+len/2]*w%MOD);
                a[i+j]=(u+v)%MOD;
                a[i+j+len/2]=(u-v+MOD)%MOD;
                w=w*wlen%MOD;
            }
        }
    }
    if(invert){ long long inv=pw(n,MOD-2); for(int& x:a) x=(int)(x*inv%MOD); }
}

int main(){
    ios::sync_with_stdio(false); cin.tie(nullptr);
    int n; cin>>n;
    vector<long long> r(n);
    int V=0;
    for(int i=0;i<n;i++){ cin>>r[i]; V=max(V,(int)r[i]); }
    int V2=2*V;
    // SPF up to V2
    vector<int> spf(V2+1,0);
    for(int i=2;i<=V2;i++){ if(spf[i]==0){ spf[i]=i; for(long long j=1LL*i*i;j<=V2;j+=i) if(spf[j]==0) spf[j]=i; } }
    auto factors=[&](int x, vector<pair<int,int>>& out){
        out.clear();
        while(x>1){ int p=spf[x], e=0; while(x%p==0){x/=p;e++;} out.push_back({p,e}); }
    };
    vector<int> m1(V2+1,0), m2(V2+1,0);
    vector<pair<int,int>> fv;
    for(int i=0;i<n;i++){
        factors((int)r[i], fv);
        for(auto& pr:fv){
            int p=pr.first, e=pr.second;
            if(e>m1[p]){ m2[p]=m1[p]; m1[p]=e; }
            else if(e==m1[p]){ m2[p]=m1[p]; }
            else if(e>m2[p]){ m2[p]=e; }
        }
    }
    // d'(x) raw divisor factor, D[x]=c[x]/d'(x)
    vector<long long> cnt(V+1,0), D(V+1,0);
    for(int i=0;i<n;i++) cnt[(int)r[i]]++;
    auto dprime=[&](int x)->long long{
        long long res=1;
        factors(x,fv);
        for(auto& pr:fv){
            int p=pr.first,e=pr.second;
            if(e==m1[p]) res=res*pw(p,m1[p]-m2[p])%MOD;
        }
        return res;
    };
    for(int x=1;x<=V;x++) if(cnt[x]){
        long long dp=dprime(x);
        D[x]=cnt[x]*pw(dp,MOD-2)%MOD;
    }
    // h[k]
    vector<long long> h(V2+1,1);
    for(int k=1;k<=V2;k++){
        factors(k,fv); long long res=1;
        for(auto& pr:fv){
            int p=pr.first,e=pr.second;
            if(e>m1[p]) res=res*pw(p,e-m1[p])%MOD;
        }
        h[k]=res;
    }
    // L mod = prod p^{m1[p]}
    long long L=1;
    for(int p=2;p<=V;p++) if(m1[p]>0) L=L*pw(p,m1[p])%MOD;
    // convolution D*D
    int N=1; while(N<2*V+1) N<<=1;
    vector<int> A(N,0);
    for(int x=1;x<=V;x++) A[x]=(int)D[x];
    ntt(A,false);
    for(int i=0;i<N;i++) A[i]=(int)(1LL*A[i]*A[i]%MOD);
    ntt(A,true);
    long long S=0;
    for(int k=2;k<=V2;k++) S=(S+1LL*A[k]*h[k])%MOD;
    // self subtract
    long long self=0;
    for(int i=0;i<n;i++){
        int x=(int)r[i];
        long long invd=pw(dprime(x),MOD-2);
        self=(self+invd*invd%MOD*h[2*x])%MOD;
    }
    long long ans=L*((S-self+MOD)%MOD)%MOD*pw(2,MOD-2)%MOD;
    cout<<ans<<"\n";
    return 0;
}
