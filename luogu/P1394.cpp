#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<long long> h(n+1);
    for(int i=1;i<=n;i++){ if(scanf("%lld",&h[i])!=1) return 0; }
    vector<vector<int>> g(n+1);
    for(int i=0;i<m;i++){
        int u,v; if(scanf("%d %d",&u,&v)!=2) return 0;
        g[u].push_back(v); g[v].push_back(u);
    }
    // 水库必须是唯一最高点
    long long mx=-1; int cnt=0, src=-1;
    for(int i=1;i<=n;i++){
        if(h[i]>mx){ mx=h[i]; cnt=1; src=i; }
        else if(h[i]==mx) cnt++;
    }
    if(cnt>1){ printf("Non\n"); return 0; }
    // 从 src 沿「严格下降」可到所有村庄
    vector<char> vis(n+1,0);
    queue<int> q; q.push(src); vis[src]=1; int reached=1;
    while(!q.empty()){
        int u=q.front(); q.pop();
        for(int v:g[u]) if(!vis[v] && h[v]<h[u]){ vis[v]=1; reached++; q.push(v); }
    }
    if(reached==n) printf("Oui, j'ai trouve la solution.\n%d\n", src);
    else printf("Non\n");
    return 0;
}
