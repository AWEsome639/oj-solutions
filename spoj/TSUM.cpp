#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const int SHIFT = 20000;

ll pw(ll b, ll e, ll m){ ll r=1; b%=m; while(e){ if(e&1) r=r*b%m; b=b*b%m; e>>=1; } return r; }

void ntt(vector<int>& a, bool inv, int MOD, int G){
    int n=(int)a.size();
    for(int i=1,j=0;i<n;i++){
        int bit=n>>1;
        for(; j&bit; bit>>=1) j^=bit;
        j^=bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2; len<=n; len<<=1){
        int w = (int)pw(G, (MOD-1)/len, MOD);
        if(inv) w = (int)pw(w, MOD-2, MOD);
        for(int i=0;i<n;i+=len){
            ll cur=1;
            for(int j=0;j<len/2;j++){
                int u=a[i+j];
                int v=(int)(cur*a[i+j+len/2]%MOD);
                int s=u+v; if(s>=MOD) s-=MOD;
                int d=u-v; if(d<0) d+=MOD;
                a[i+j]=s; a[i+j+len/2]=d;
                cur=cur*w%MOD;
            }
        }
    }
    if(inv){
        ll nin=pw(n, MOD-2, MOD);
        for(int i=0;i<n;i++) a[i]=(int)(a[i]*nin%MOD);
    }
}

int main(){
    int n;
    if(scanf("%d",&n)!=1) return 0;
    vector<int> val(n);
    for(int i=0;i<n;i++) scanf("%d",&val[i]);
    int maxIdx = 0;
    for(int i=0;i<n;i++) maxIdx = max(maxIdx, val[i]+SHIFT);
    int sz=1; while(sz < 3*maxIdx+2 || sz < 2) sz<<=1;
    const int P1=998244353, G1=3, P2=1004535809, G2=3;
    vector<ll> c1a, c2a, ra;
    int mods[2]={P1,P2}; int gens[2]={G1,G2};
    vector<vector<int> > res(2, vector<int>());
    vector<ll> R(sz,0);
    for(int i=0;i<n;i++){
        int e = 3*(val[i]+SHIFT);
        if(e < sz) R[e]++;
    }
    for(int pi=0; pi<2; pi++){
        int MOD=mods[pi], G=gens[pi];
        vector<int> A(sz,0), Q(sz,0);
        for(int i=0;i<n;i++) A[val[i]+SHIFT]++;
        for(int i=0;i<n;i++) Q[2*(val[i]+SHIFT)]++;
        ntt(A,false,MOD,G);
        ntt(Q,false,MOD,G);
        vector<int> A3(sz), AQ(sz);
        for(int i=0;i<sz;i++){
            ll x=A[i];
            A3[i]=(int)(x*x%MOD*x%MOD);
            AQ[i]=(int)((ll)A[i]*Q[i]%MOD);
        }
        ntt(A3,true,MOD,G);
        ntt(AQ,true,MOD,G);
        vector<int> cur(sz);
        for(int i=0;i<sz;i++){
            ll v = (ll)A3[i] - 3LL*AQ[i]%MOD + 2LL*(ll)(i<sz? (R[i]%MOD):0);
            v %= MOD; if(v<0) v+=MOD;
            cur[i]=(int)v;
        }
        res[pi]=cur;
    }
    ll p1=P1;
    ll invP1 = pw(p1 % P2, P2-2, P2);
    char buf[64];
    for(int i=0;i<sz;i++){
        ll r1=res[0][i], r2=res[1][i];
        ll t = ((r2 - r1) % P2 + P2) % P2 * invP1 % P2;
        ll full = r1 + p1 * t;
        if(full==0) continue;
        ll sum = (ll)i - 3LL*SHIFT;
        printf("%lld : %lld\n", sum, full/6);
    }
    return 0;
}
