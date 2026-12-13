#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD=1000000007LL;
int N;
vector<int> A,pminv,pmaxv;
vector<ll> sp,sT; // prefix sums of p and T(p) over x1
ll T(ll k){ return k*(k+1)/2%MOD; }
ll U(ll k){ return k*(k-1)/2%MOD; }
int main(){
    if(scanf("%d",&N)!=1) return 0;
    A.assign(N,0);
    for(int i=0;i<N;i++){int x,y; if(scanf("%d %d",&x,&y)!=2) return 0; A[x]=y;}
    pminv.assign(N,0); pmaxv.assign(N,0);
    pminv[0]=A[0];
    for(int i=1;i<N;i++) pminv[i]=min(pminv[i-1],A[i]);
    pmaxv[N-1]=A[N-1];
    for(int i=N-2;i>=0;i--) pmaxv[i]=max(pmaxv[i+1],A[i]);
    // prefix sums over x1 in [0..N-1] of p and T(p)
    sp.assign(N+1,0); sT.assign(N+1,0);
    for(int i=0;i<N;i++){
        sp[i+1]=(sp[i]+pminv[i])%MOD;
        sT[i+1]=(sT[i]+U(pminv[i]))%MOD;
    }
    ll ans=0;
    for(int x2=1;x2<N;x2++){
        int M=pmaxv[x2];
        // pmin non-increasing: find first index l with pminv[l] <= M, among [0,x2-1]
        int lo=0,hi=x2-1,pos=x2; // pos = first index with pmin<=M
        while(lo<=hi){ int mid=(lo+hi)>>1; if(pminv[mid]<=M){pos=mid;hi=mid-1;} else lo=mid+1; }
        if(pos>=x2) continue;
        ll cnt=x2-pos;
        ll sumP=(sp[x2]-sp[pos])%MOD; if(sumP<0) sumP+=MOD;
        ll sumT=(sT[x2]-sT[pos])%MOD; if(sumT<0) sumT+=MOD;
        ll c=(cnt%MOD)*T(M)%MOD;
        c=(c - (M%MOD)*sumP%MOD + MOD)%MOD;
        c=(c+sumT)%MOD;
        ans=(ans+c)%MOD;
    }
    printf("%lld\n",ans%MOD);
    return 0;
}
