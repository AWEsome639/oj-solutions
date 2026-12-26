#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static ll modpow(ll a, ll e, ll mod){
    ll r=1%mod;
    while(e){ if(e&1) r=(__int128)r*a%mod; a=(__int128)a*a%mod; e>>=1; }
    return r;
}
static void ntt(vector<int>& a, bool invert, int mod, int root){
    int n=a.size();
    for(int i=1,j=0;i<n;i++){
        int bit=n>>1;
        for(; j&bit; bit>>=1) j^=bit;
        j^=bit;
        if(i<j) swap(a[i],a[j]);
    }
    for(int len=2; len<=n; len<<=1){
        int wlen=(int)modpow(root, (mod-1)/len, mod);
        if(invert) wlen=(int)modpow(wlen, mod-2, mod);
        for(int i=0;i<n;i+=len){
            ll w=1;
            int half=len>>1;
            for(int j=0;j<half;j++){
                int u=a[i+j];
                int v=(int)(a[i+j+half]*w%mod);
                int x=u+v; if(x>=mod) x-=mod;
                int y=u-v; if(y<0) y+=mod;
                a[i+j]=x; a[i+j+half]=y;
                w=w*wlen%mod;
            }
        }
    }
    if(invert){
        ll invN=modpow(n, mod-2, mod);
        for(int &x: a) x=(int)(x*invN%mod);
    }
}
int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    const int P1=998244353, G1=3;
    const int P2=1004535809, G2=3;
    ll invP1modP2=modpow(P1%P2, P2-2, P2);
    while(T--){
        int n; scanf("%d",&n);
        vector<int> a(n+1), b(n+1);
        for(int i=0;i<=n;i++) scanf("%d",&a[i]);
        for(int i=0;i<=n;i++) scanf("%d",&b[i]);
        int need=2*n+1;
        int sz=1; while(sz<need) sz<<=1;
        vector<int> a1(sz,0), b1(sz,0), a2(sz,0), b2(sz,0);
        for(int i=0;i<=n;i++){
            a1[i]=((a[i]%P1)+P1)%P1; b1[i]=((b[i]%P1)+P1)%P1;
            a2[i]=((a[i]%P2)+P2)%P2; b2[i]=((b[i]%P2)+P2)%P2;
        }
        ntt(a1,false,P1,G1); ntt(b1,false,P1,G1);
        for(int i=0;i<sz;i++) a1[i]=(ll)a1[i]*b1[i]%P1;
        ntt(a1,true,P1,G1);
        ntt(a2,false,P2,G2); ntt(b2,false,P2,G2);
        for(int i=0;i<sz;i++) a2[i]=(ll)a2[i]*b2[i]%P2;
        ntt(a2,true,P2,G2);
        for(int i=0;i<need;i++){
            ll r1=a1[i], r2=a2[i];
            ll diff=(r2-r1)%P2; if(diff<0) diff+=P2;
            ll t=(__int128)diff*invP1modP2%P2;
            __int128 val=(__int128)r1 + (__int128)P1*t;
            ll out=(ll)val;
            if(i) putchar(' ');
            printf("%lld", out);
        }
        printf("\n");
    }
    return 0;
}
