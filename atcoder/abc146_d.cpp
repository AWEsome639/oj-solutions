#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    vector<vector<pair<int,int>>> g(n+1);
    vector<int> deg(n+1,0);
    for(int i=0;i<n-1;i++){
        int a,b; scanf("%d %d",&a,&b);
        g[a].push_back({b,i}); g[b].push_back({a,i});
        deg[a]++; deg[b]++;
    }
    int K=1; for(int i=1;i<=n;i++) if(deg[i]>K) K=deg[i];
    vector<int> col(n-1,-1), par(n+1,0), pc(n+1,0);
    vector<char> vis(n+1,0);
    queue<int> q; q.push(1); vis[1]=1;
    while(!q.empty()){
        int v=q.front(); q.pop();
        int c=1;
        if(c==pc[v]) c++;
        for(size_t i=0;i<g[v].size();i++){
            int u=g[v][i].first, id=g[v][i].second;
            if(u==par[v]) continue;
            col[id]=c;
            pc[u]=c; par[u]=v;
            c++;
            if(c==pc[v]) c++;
            vis[u]=1;
            q.push(u);
        }
    }
    printf("%d\n",K);
    for(int i=0;i<n-1;i++) printf("%d\n",col[i]);
    return 0;
}
