#include <cstdio>
#include <vector>
#include <algorithm>
#include <queue>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> a(n+1);
    for(int i=1;i<=n;i++){ if(scanf("%lld",&a[i])!=1) return 0; }
    vector<vector<int>> g(n+1);
    for(int i=0;i<n-1;i++){
        int u,v; if(scanf("%d %d",&u,&v)!=2) return 0;
        g[u].push_back(v); g[v].push_back(u);
    }
    // 迭代 BFS 求父与序
    vector<int> par(n+1,0), ord;
    vector<char> vis(n+1,0);
    queue<int> q; q.push(1); vis[1]=1;
    while(!q.empty()){
        int u=q.front(); q.pop(); ord.push_back(u);
        for(int v:g[u]) if(!vis[v]){ vis[v]=1; par[v]=u; q.push(v); }
    }
    vector<ll> f(n+1,0);
    ll ans=-(ll)4e18;
    for(int i=(int)ord.size()-1;i>=0;i--){
        int u=ord[i];
        f[u]=a[u];
        for(int v:g[u]) if(par[v]==u && f[v]>0) f[u]+=f[v];
        if(f[u]>ans) ans=f[u];
    }
    printf("%lld\n", ans);
    return 0;
}
