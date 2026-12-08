#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int n,m;
vector<ll> a;
bool feasible(ll x){   // 是否存在长度>=m、1000*平均 >= x 的连续子段
    // b_i = 1000*a_i - x，求长度>=m 的最大子段和 >= 0
    ll pre=0, mn=0, best=-(ll)4e18;
    vector<ll> P(n+1,0);
    for(int i=1;i<=n;i++) P[i]=P[i-1]+1000*a[i-1]-x;
    mn=P[0];
    for(int i=m;i<=n;i++){
        // 用 P[i-m] 作为左端
        if(P[i-m]<mn) mn=P[i-m];
        if(P[i]-mn>best) best=P[i]-mn;
    }
    return best>=0;
}
int main(){
    if(scanf("%d %d",&n,&m)!=2)return 0;
    a.assign(n,0);
    ll mx=0, mnv=0;
    for(int i=0;i<n;i++){ if(scanf("%lld",&a[i])!=1) return 0; mx=max(mx,a[i]); mnv=min(mnv,a[i]); }
    ll lo=1000*mnv, hi=1000*mx, ans=lo;
    while(lo<=hi){
        ll mid=lo+(hi-lo)/2;
        if(feasible(mid)){ ans=mid; lo=mid+1; }
        else hi=mid-1;
    }
    printf("%lld\n", ans);
    return 0;
}
