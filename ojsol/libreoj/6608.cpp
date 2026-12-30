#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;
const ll G = 3;

ll modpow(ll a, ll e){ ll r=1; a%=MOD; while(e){ if(e&1)r=r*a%MOD; a=a*a%MOD; e>>=1;} return r;}

void ntt(vector<ll>& a, bool inv){
    int n=a.size();
    for(int i=1,j=0;i<n;i++){
        int bit=n>>1;
        for(;j&bit;bit>>=1) j^=bit;
        j^=bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2;len<=n;len<<=1){
        ll w=modpow(G,(MOD-1)/len);
        if(inv) w=modpow(w,MOD-2);
        for(int i=0;i<n;i+=len){
            ll wn=1;
            for(int j=0;j<len/2;j++){
                ll u=a[i+j], v=a[i+j+len/2]*wn%MOD;
                a[i+j]=(u+v)%MOD;
                a[i+j+len/2]=(u-v+MOD)%MOD;
                wn=wn*w%MOD;
            }
        }
    }
    if(inv){ ll ninv=modpow(n,MOD-2); for(ll&x:a) x=x*ninv%MOD; }
}

int main(){
    ios::sync_with_stdio(false); cin.tie(0);
    int n,m; cin>>n>>m;
    int N=max(2*n,m);
    vector<ll> fact(N+1), invfact(N+1);
    fact[0]=1;
    for(int i=1;i<=N;i++) fact[i]=fact[i-1]*i%MOD;
    invfact[N]=modpow(fact[N],MOD-2);
    for(int i=N;i>=1;i--) invfact[i-1]=invfact[i]*i%MOD;
    auto C=[&](int a,int b)->ll{
        if(b<0||b>a||a<0) return 0;
        return fact[a]*invfact[b]%MOD*invfact[a-b]%MOD;
    };
    ll inv2=(MOD+1)/2;
    ll pow2n=modpow(2,n);

    // B_i = A_i / i!,  A_i = (-1)^i C(n,i) i! 2^i (2n-2i)! / 2^n
    int L=1; while(L<2*(n+1)) L<<=1;
    vector<ll> B(L,0), D(L,0);
    ll inv2n=modpow(modpow(2,n),MOD-2);
    for(int i=0;i<=n;i++){
        ll comb=C(n,i);
        ll Ai=comb*fact[i]%MOD;
        Ai=Ai*modpow(2,i)%MOD;
        Ai=Ai*fact[2*n-2*i]%MOD;
        Ai=Ai*modpow(inv2n,1)%MOD;
        if(i&1) Ai=(MOD-Ai)%MOD;
        B[i]=Ai*invfact[i]%MOD;
    }
    for(int j=0;j<=n;j++) D[j]=invfact[j];
    ntt(B,false); ntt(D,false);
    for(int i=0;i<L;i++) B[i]=B[i]*D[i]%MOD;
    ntt(B,true);

    ll ans=0;
    ll inv2pow=1;
    for(int k=0;k<=n;k++){
        ll Sk=fact[k]*inv2pow%MOD*B[k]%MOD;
        ll term=C(m,k)*C(m-k,2*n-2*k)%MOD*Sk%MOD;
        ans=(ans+term)%MOD;
        inv2pow=inv2pow*inv2%MOD;
    }
    cout<<ans<<"\n";
    return 0;
}
