#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int n;
vector<ll> a;
ll phi(ll x){
    ll r=x, t=x;
    for(ll p=2;p*p<=t;p++) if(t%p==0){ while(t%p==0)t/=p; r=r/p*(p-1); }
    if(t>1) r=r/t*(t-1);
    return r;
}
ll pw(ll base,ll e,ll md){
    base%=md; ll r=1%md;
    while(e){ if(e&1) r=r*base%md; base=base*base%md; e>>=1; }
    return r;
}
// tower(i) >= cap ?
bool isBig(int i,ll cap){
    if(cap<=1) return true;
    if(i==n-1) return a[i]>=cap;
    ll v=a[i];
    if(v<=1) return v>=cap;
    // 求最小 t 使 v^t >= cap
    ll t=0, cur=1;
    while(cur<cap){ cur*=v; t++; if(t>70) break; }
    return isBig(i+1,t);
}
ll f(int i,ll md){
    if(md==1) return 0;
    if(i==n-1) return a[i]%md;
    ll ph=phi(md);
    ll e=f(i+1,ph);
    if(isBig(i+1,ph)) e+=ph;
    return pw(a[i], e, md);
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    a.resize(n);
    for(int i=0;i<n;i++){ if(scanf("%lld",&a[i])!=1) return 0; }
    printf("%lld\n", f(0,10007));
    return 0;
}
