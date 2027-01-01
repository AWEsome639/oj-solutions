#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
static const ll MOD = 1000000007LL;
static ll pw(ll b, ll e){ b%=MOD; if(b<0)b+=MOD; ll r=1; while(e>0){ if(e&1) r=r*b%MOD; b=b*b%MOD; e>>=1; } return r; }

int main(){
    int T;
    if(scanf("%d",&T)!=1) return 0;
    vector<ll> qn(T), qa(T), qr(T);
    ll maxr = 0;
    for(int i=0;i<T;i++){
        scanf("%lld %lld %lld",&qn[i],&qa[i],&qr[i]);
        if(qr[i]>maxr) maxr = qr[i];
    }
    ll M = maxr + 3;
    vector<ll> fact(M+1), invfact(M+1);
    fact[0]=1;
    for(ll i=1;i<=M;i++) fact[i]=fact[i-1]*i%MOD;
    invfact[M]=pw(fact[M],MOD-2);
    for(ll i=M;i>0;i--) invfact[i-1]=invfact[i]*i%MOD;

    for(int t=0;t<T;t++){
        ll N=qn[t], a=qa[t]%MOD, r=qr[t];
        int m = (int)(r+2);
        ll inva = pw(a, MOD-2);
        vector<ll> A(m+1), B(m+1);
        A[1]=1; B[1]=0;
        for(int x=1;x<m;x++){
            A[x+1]=A[x]*inva%MOD;
            B[x+1]=(pw(x,r)+B[x])%MOD*inva%MOD;
        }
        /* pin the unique polynomial solution by killing the (r+1)-th forward difference */
        int n1=(int)r+1;
        ll f=fact[n1], ca=0, cb=0;
        for(int j=0;j<=n1;j++){
            ll c = f*invfact[j]%MOD*invfact[n1-j]%MOD;
            if((n1-j)&1) c = (MOD-c)%MOD;
            ca = (ca + c*A[1+j])%MOD;
            cb = (cb + c*B[1+j])%MOD;
        }
        ll u = (MOD-cb)%MOD*pw(ca,MOD-2)%MOD;   /* q(1) */

        ll X=(N+1)%MOD, res;
        if(X>=1 && X<=(ll)m){
            int idx=(int)X;
            res=(A[idx]*u+B[idx])%MOD;
        } else {
            vector<ll> pre(m+2), suf(m+3);
            pre[0]=1;
            for(int j=1;j<=m;j++) pre[j]=pre[j-1]*((X-j+MOD)%MOD)%MOD;
            suf[m+1]=1;
            for(int j=m;j>=1;j--) suf[j]=suf[j+1]*((X-j+MOD)%MOD)%MOD;
            res=0;
            for(int j=1;j<=m;j++){
                ll y=(A[j]*u+B[j])%MOD;
                ll num=pre[j-1]*suf[j+1]%MOD;
                ll den=invfact[j-1]*invfact[m-j]%MOD;
                ll term=y*num%MOD*den%MOD;
                if((m-j)&1) term=(MOD-term)%MOD;
                res=(res+term)%MOD;
            }
        }
        ll ans = (pw(a,N+1)*res%MOD - a*u%MOD + MOD)%MOD;
        printf("%lld\n",ans);
    }
    return 0;
}
