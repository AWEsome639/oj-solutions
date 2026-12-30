#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
using namespace std;
struct E{int to,rev,cap;};
static vector<vector<E> > g;
static vector<int> lvl, it;
static void add(int u,int v,int c){
    E a={v,(int)g[v].size(),c}, b={u,(int)g[u].size(),0};
    g[u].push_back(a); g[v].push_back(b);
}
static bool bfs(int s,int t){
    lvl.assign(g.size(),-1); queue<int> q; lvl[s]=0; q.push(s);
    while(!q.empty()){ int u=q.front(); q.pop();
        for(size_t i=0;i<g[u].size();++i){ E &e=g[u][i]; if(e.cap>0 && lvl[e.to]<0){ lvl[e.to]=lvl[u]+1; q.push(e.to);} } }
    return lvl[t]>=0;
}
static int dfs(int u,int t,int f){
    if(u==t) return f;
    for(int &i=it[u]; i<(int)g[u].size(); ++i){ E &e=g[u][i];
        if(e.cap>0 && lvl[e.to]==lvl[u]+1){ int d=dfs(e.to,t,min(f,e.cap)); if(d>0){ e.cap-=d; g[e.to][e.rev].cap+=d; return d; } } }
    return 0;
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n,m; if(scanf("%d %d",&n,&m)!=2) break;
        long long total=0; vector<int> price(n+1);
        for(int i=1;i<=n;i++){ scanf("%d",&price[i]); total+=price[i]; }
        vector<int> val(m+1);
        for(int j=1;j<=m;j++) scanf("%d",&val[j]);
        int S=0, TT=1+n+m;
        g.assign(TT+1, vector<E>());
        for(int i=1;i<=n;i++) add(S, i, price[i]);
        for(int j=1;j<=m;j++){
            int k; scanf("%d",&k);
            add(1+n+j-1, TT, val[j]);
            for(int x=0;x<k;x++){ int id; scanf("%d",&id); if(id>=1&&id<=n) add(id, 1+n+j-1, 1000000000); }
        }
        int flow=0;
        while(bfs(S,TT)){ it.assign(g.size(),0); int f; while((f=dfs(S,TT,1000000000))>0) flow+=f; }
        printf("%lld\n", total-flow);
    }
    return 0;
}
