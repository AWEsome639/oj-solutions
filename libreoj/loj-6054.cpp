#include <bits/stdc++.h>
using namespace std;
const long long MOD=1000000007;
typedef long long ll;

ll modpow(ll a,ll e){ll r=1;a%=MOD;if(a<0)a+=MOD;while(e){if(e&1)r=r*a%MOD;a=a*a%MOD;e>>=1;}return r;}

int main(){
    string ns; ll k;
    cin>>ns>>k;
    ll nmod=0, nph=0; // n mod p, n mod (p-1)
    for(char c:ns){ nmod=(nmod*10+(c-'0'))%MOD; nph=(nph*10+(c-'0'))%(MOD-1); }
    int K=(int)k;
    int M=K+1;
    vector<ll> S(M+1);
    S[0]=0;
    for(int i=1;i<=M;i++){
        ll ik=modpow(i,k);
        S[i]=(2*S[i-1]+ik)%MOD;
    }
    vector<ll> fact(M+1), invfact(M+1);
    fact[0]=1;
    for(int i=1;i<=M;i++) fact[i]=fact[i-1]*i%MOD;
    invfact[M]=modpow(fact[M],MOD-2);
    for(int i=M;i>=1;i--) invfact[i-1]=invfact[i]*i%MOD;
    auto Cmb=[&](int n,int j)->ll{ return fact[n]*invfact[j]%MOD*invfact[n-j]%MOD; };

    ll num=0, den=0;
    for(int j=0;j<=M;j++){
        ll coef=Cmb(M,j);
        if((M-j)&1) coef=MOD-coef;
        num=(num+coef*S[j])%MOD;
        ll p2=modpow(2,j);
        den=(den+coef*p2)%MOD;
    }
    ll C=num*modpow(den,MOD-2)%MOD;

    vector<ll> P(K+1);
    ll p2=1;
    for(int j=0;j<=K;j++){
        P[j]=(S[j]-C*p2%MOD+MOD)%MOD;
        p2=p2*2%MOD;
    }
    // interpolate P at x = n-1
    ll x=(nmod-1+MOD)%MOD;
    ll px;
    if(x<=K) px=P[x];
    else{
        ll numx=1;
        for(int j=0;j<=K;j++) numx=numx*(x-j+MOD)%MOD;
        px=0;
        for(int i=0;i<=K;i++){
            ll denom=invfact[i]*invfact[K-i]%MOD;
            if((K-i)&1) denom=MOD-denom;
            ll li=numx*modpow((x-i+MOD)%MOD,MOD-2)%MOD*denom%MOD;
            px=(px+P[i]*li)%MOD;
        }
    }
    ll pow2=modpow(2,(nph-1+(MOD-1))%(MOD-1));
    ll nk=modpow(nmod,k);
    ll ans=(C*pow2%MOD+px+nk)%MOD;
    printf("%lld\n",ans);
    return 0;
}
// Time: O(k log k), Memory: O(k)
