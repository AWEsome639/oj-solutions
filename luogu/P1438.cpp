#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
struct BIT{
    int n; vector<ll> t;
    BIT(int n=0):n(n),t(n+2,0){}
    void add(int i,ll v){ for(;i<=n;i+=i&-i) t[i]+=v; }
    ll sum(int i){ ll s=0; for(;i>0;i-=i&-i) s+=t[i]; return s; }
};
// 区间加 + 前缀和：两个 BIT
struct RangeBIT{
    int n; BIT A,B;
    RangeBIT(int n):n(n),A(n),B(n){}
    void addRange(int l,int r,ll v){
        if(l>r) return;
        A.add(l,v); if(r+1<=n) A.add(r+1,-v);
        B.add(l,v*(l-1)); if(r+1<=n) B.add(r+1,-v*r);
    }
    ll prefix(int p){ return A.sum(p)*p - B.sum(p); }
};
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<ll> a(n+1);
    for(int i=1;i<=n;i++){ if(scanf("%lld",&a[i])!=1) return 0; }
    RangeBIT bit(n);
    // 差分 d_i = a_i - a_{i-1}
    for(int i=1;i<=n;i++){ ll d=a[i]-(i>1?a[i-1]:0); bit.addRange(i,i,d); }
    while(m--){
        int opt; if(scanf("%d",&opt)!=1) return 0;
        if(opt==1){
            int l,r; ll K,D;
            if(scanf("%d %d %lld %lld",&l,&r,&K,&D)!=4) return 0;
            // d_l += K
            bit.addRange(l,l,K);
            // d_{l+1..r} += D
            if(l+1<=r) bit.addRange(l+1,r,D);
            // d_{r+1} -= K + (r-l)*D
            if(r+1<=n) bit.addRange(r+1,r+1,-(K+(ll)(r-l)*D));
        } else {
            int p; if(scanf("%d",&p)!=1) return 0;
            printf("%lld\n", bit.prefix(p));
        }
    }
    return 0;
}
