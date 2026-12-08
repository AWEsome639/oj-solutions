#include <cstdio>
#include <vector>
using namespace std;
typedef long long ll;
int n,m;
vector<ll> r, d, s, t;
bool check(int k){   // 前 k 个订单是否可行
    vector<ll> diff(n+2,0);
    for(int i=1;i<=k;i++){
        diff[s[i]]+=d[i];
        diff[t[i]+1]-=d[i];
    }
    ll cur=0;
    for(int i=1;i<=n;i++){
        cur+=diff[i];
        if(cur>r[i]) return false;
    }
    return true;
}
int main(){
    if(scanf("%d %d",&n,&m)!=2)return 0;
    r.assign(n+1,0);
    for(int i=1;i<=n;i++){ if(scanf("%lld",&r[i])!=1) return 0; }
    d.assign(m+1,0); s.assign(m+1,0); t.assign(m+1,0);
    for(int i=1;i<=m;i++){ if(scanf("%lld %lld %lld",&d[i],&s[i],&t[i])!=3) return 0; }
    if(check(m)){ printf("0\n"); return 0; }
    int lo=1, hi=m, ans=m;
    while(lo<=hi){
        int mid=(lo+hi)>>1;
        if(check(mid)) lo=mid+1;
        else { ans=mid; hi=mid-1; }
    }
    printf("-1\n%d\n", ans);
    return 0;
}
