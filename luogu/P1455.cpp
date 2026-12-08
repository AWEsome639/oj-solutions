#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
int par[100005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    int n,m,w;
    if(scanf("%d %d %d",&n,&m,&w)!=3)return 0;
    vector<ll> c(n+1), d(n+1);
    for(int i=1;i<=n;i++){ if(scanf("%lld %lld",&c[i],&d[i])!=2) return 0; }
    for(int i=1;i<=n;i++) par[i]=i;
    for(int i=0;i<m;i++){
        int u,v; if(scanf("%d %d",&u,&v)!=2) return 0;
        int ru=find(u), rv=find(v);
        if(ru!=rv) par[ru]=rv;
    }
    // 合并每个连通块的代价与价值
    vector<ll> cc(n+1,0), dd(n+1,0);
    vector<char> used(n+1,0);
    for(int i=1;i<=n;i++){
        int r=find(i);
        cc[r]+=c[i]; dd[r]+=d[i];
    }
    // 0/1 背包
    vector<ll> dp(w+1,0);
    for(int i=1;i<=n;i++){
        if(cc[i]==0 && dd[i]==0) continue;
        if(find(i)!=i) continue;
        ll cost=cc[i], val=dd[i];
        for(int t=w;t>=cost;t--) dp[t]=max(dp[t], dp[t-cost]+val);
    }
    printf("%lld\n", dp[w]);
    return 0;
}
