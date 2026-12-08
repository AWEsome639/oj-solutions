#include <cstdio>
#include <vector>
#include <cmath>
using namespace std;
typedef long long ll;
int n,m;
ll s;
vector<ll> w,v;
vector<int> L,R;
ll calc(ll W){
    vector<ll> cnt(n+1,0), sum(n+1,0);
    for(int i=1;i<=n;i++){
        cnt[i]=cnt[i-1]+(w[i]>=W?1:0);
        sum[i]=sum[i-1]+(w[i]>=W?v[i]:0);
    }
    ll y=0;
    for(int i=1;i<=m;i++){
        ll c=cnt[R[i]]-cnt[L[i]-1];
        ll sm=sum[R[i]]-sum[L[i]-1];
        y+=c*sm;
    }
    return y;
}
int main(){
    if(scanf("%d %d %lld",&n,&m,&s)!=3)return 0;
    w.assign(n+1,0); v.assign(n+1,0);
    for(int i=1;i<=n;i++){ if(scanf("%lld %lld",&w[i],&v[i])!=2) return 0; }
    L.assign(m+1,0); R.assign(m+1,0);
    for(int i=1;i<=m;i++){ if(scanf("%d %d",&L[i],&R[i])!=2) return 0; }
    // 二分 W，y 关于 W 单调递减
    ll lo=1, hi=2000000, ans=-1;
    ll best=(ll)4e18;
    while(lo<=hi){
        ll mid=(lo+hi)>>1;
        ll y=calc(mid);
        ll d=llabs(y-s);
        if(d<best) best=d;
        if(y>s) lo=mid+1;
        else if(y<s) hi=mid-1;
        else break;
    }
    printf("%lld\n", best);
    return 0;
}
