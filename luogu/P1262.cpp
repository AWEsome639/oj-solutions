#include <cstdio>
#include <vector>
#include <algorithm>
#include <stack>
using namespace std;
const int MAXN=3005;
int n;
vector<int> g[MAXN], rg[MAXN];
int dfn[MAXN], low[MAXN], comp[MAXN], timer=0, cid=0;
bool inst[MAXN];
stack<int> st;
void tarjan(int u){
    dfn[u]=low[u]=++timer; st.push(u); inst[u]=true;
    for(int v:g[u]){
        if(!dfn[v]){ tarjan(v); low[u]=min(low[u],low[v]); }
        else if(inst[v]) low[u]=min(low[u],dfn[v]);
    }
    if(low[u]==dfn[u]){
        cid++;
        while(true){
            int w=st.top(); st.pop(); inst[w]=false;
            comp[w]=cid;
            if(w==u)break;
        }
    }
}
int main(){
    if(scanf("%d",&n)!=1)return 0;
    int p; if(scanf("%d",&p)!=1)return 0;
    const int INF=1000000000;
    vector<int> cost(n+1, INF);
    for(int i=0;i<p;i++){
        int x,c; if(scanf("%d %d",&x,&c)!=2) return 0;
        cost[x]=min(cost[x],c);
    }
    int r; if(scanf("%d",&r)!=1)return 0;
    for(int i=0;i<r;i++){
        int a,b; if(scanf("%d %d",&a,&b)!=2) return 0;
        g[a].push_back(b); rg[b].push_back(a);
    }
    for(int i=1;i<=n;i++) if(!dfn[i]) tarjan(i);
    // 每个 SCC 的最小收买费用 + 入度
    vector<int> minCost(cid+1, INF);
    vector<int> indeg(cid+1, 0);
    for(int u=1;u<=n;u++){
        int cu=comp[u];
        minCost[cu]=min(minCost[cu], cost[u]);
        for(int v:g[u]) if(comp[v]!=comp[u]) indeg[comp[v]]++;
    }
    int total=0;
    bool ok=true; int bad=-1;
    for(int c=1;c<=cid;c++){
        if(indeg[c]==0){
            if(minCost[c]>=INF){ ok=false; }
            else total+=minCost[c];
        }
    }
    if(ok){ printf("YES\n%d\n", total); return 0; }
    // 找不能控制的最小编号间谍：在「入度 0 且不可收买」的 SCC 里取编号最小
    // 但更准确：从不可收买且入度 0 的 SCC 出发可达的都不可控制？不，题目要求输出「一个不能被控制的间谍」
    // 标准做法：所有入度 0 且不收买的 SCC 中的点都不可控（可达的也可能可控，但入度 0 的必不收买）
    for(int u=1;u<=n;u++){
        int c=comp[u];
        if(indeg[c]==0 && minCost[c]>=INF){ printf("NO\n%d\n", u); return 0; }
    }
    printf("NO\n-1\n");
    return 0;
}
