#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
struct Edge{int u,v,w;};
int par[1005];
int find(int x){ while(par[x]!=x){ par[x]=par[par[x]]; x=par[x]; } return x; }
int main(){
    int n,m,k;
    if(scanf("%d %d %d",&n,&m,&k)!=3)return 0;
    vector<Edge> e(m);
    for(int i=0;i<m;i++){ if(scanf("%d %d %d",&e[i].u,&e[i].v,&e[i].w)!=3) return 0; }
    for(int i=1;i<=n;i++) par[i]=i;
    sort(e.begin(), e.end(), [](const Edge&a,const Edge&b){ return a.w<b.w; });
    int comps=n; long long cost=0;
    for(auto&ed:e){
        if(comps==k) break;
        int ru=find(ed.u), rv=find(ed.v);
        if(ru!=rv){ par[ru]=rv; comps--; cost+=ed.w; }
    }
    if(comps!=k) printf("No Answer\n");
    else printf("%lld\n", cost);
    return 0;
}
