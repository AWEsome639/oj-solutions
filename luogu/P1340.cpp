#include <cstdio>
#include <vector>
#include <climits>
using namespace std;
typedef long long ll;
const ll INF=(ll)4e18;
int main(){
    int n,w;
    if(scanf("%d %d",&n,&w)!=2)return 0;
    vector<vector<ll>> g(n+1, vector<ll>(n+1, INF));
    vector<int> U(w),V(w); vector<ll> W(w);
    for(int i=0;i<w;i++){ if(scanf("%d %d %lld",&U[i],&V[i],&W[i])!=3) return 0; }
    // 每周加入一条边后跑 Prim O(n^2)
    for(int i=1;i<=n;i++) g[i][i]=0;
    for(int t=0;t<w;t++){
        int u=U[t], v=V[t]; ll wt=W[t];
        if(wt<g[u][v]){ g[u][v]=wt; g[v][u]=wt; }
        // Prim
        vector<ll> d(n+1, INF);
        vector<char> vis(n+1,0);
        d[1]=0;
        ll total=0; bool ok=true;
        for(int it=0;it<n;it++){
            int x=-1;
            for(int i=1;i<=n;i++) if(!vis[i] && (x<0||d[i]<d[x])) x=i;
            if(x<0||d[x]>=INF){ ok=false; break; }
            vis[x]=1; total+=d[x];
            for(int i=1;i<=n;i++) if(!vis[i] && g[x][i]<d[i]) d[i]=g[x][i];
        }
        if(!ok) printf("-1\n");
        else printf("%lld\n", total);
    }
    return 0;
}
