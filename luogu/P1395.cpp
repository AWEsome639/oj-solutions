#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<vector<int>> g(n+1);
    for(int i=0;i<n-1;i++){
        int a,b; if(scanf("%d %d",&a,&b)!=2) return 0;
        g[a].push_back(b); g[b].push_back(a);
    }
    vector<int> par(n+1,0), ord, dep(n+1,0), sz(n+1,0);
    vector<char> vis(n+1,0);
    queue<int> q; q.push(1); vis[1]=1; par[1]=0;
    while(!q.empty()){
        int u=q.front(); q.pop(); ord.push_back(u);
        for(int v:g[u]) if(!vis[v]){ vis[v]=1; par[v]=u; dep[v]=dep[u]+1; q.push(v); }
    }
    for(int i=(int)ord.size()-1;i>=0;i--){
        int u=ord[i]; sz[u]=1;
        for(int v:g[u]) if(v!=par[u]) sz[u]+=sz[v];
    }
    vector<ll> f(n+1,0);
    ll d0=0; for(int i=1;i<=n;i++) d0+=dep[i];
    f[1]=d0;
    for(int i=1;i<(int)ord.size();i++){
        int u=ord[i];
        f[u]=f[par[u]] + (ll)n - 2LL*sz[u];
    }
    int best=1;
    for(int i=2;i<=n;i++){ if(f[i]<f[best]) best=i; }
    printf("%d %lld\n", best, f[best]);
    return 0;
}
