#include <cstdio>
#include <cstring>
using namespace std;
int n, m;
int head[20005], nxt[50005], to[50005], ec;
int headr[20005], nxtr[50005], tor[50005], ecr;
int order[20005], oc;
char vis[20005];
int comp[20005], cc;
void add(int u,int v){ to[ec]=v; nxt[ec]=head[u]; head[u]=ec++; tor[ecr]=u; nxtr[ecr]=headr[v]; headr[v]=ecr++; }
void dfs1(int u){
    vis[u]=1;
    for(int e=head[u];e!=-1;e=nxt[e]) if(!vis[to[e]]) dfs1(to[e]);
    order[oc++]=u;
}
void dfs2(int u){
    comp[u]=cc;
    for(int e=headr[u];e!=-1;e=nxtr[e]) if(comp[tor[e]]==-1) dfs2(tor[e]);
}
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    int indeg[20005], outdeg[20005];
    while(T--){
        scanf("%d %d",&n,&m);
        memset(head,-1,sizeof(head)); memset(headr,-1,sizeof(headr)); ec=ecr=0;
        for(int i=0;i<m;i++){ int a,b; scanf("%d %d",&a,&b); a--; b--; if(a!=b) add(a,b); }
        memset(vis,0,sizeof(vis)); oc=0;
        for(int i=0;i<n;i++) if(!vis[i]) dfs1(i);
        memset(comp,-1,sizeof(comp)); cc=0;
        for(int i=n-1;i>=0;i--) if(comp[order[i]]==-1){ dfs2(order[i]); cc++; }
        if(cc==1){ printf("0\n"); continue; }
        memset(indeg,0,sizeof(indeg)); memset(outdeg,0,sizeof(outdeg));
        for(int u=0;u<n;u++){
            for(int e=head[u];e!=-1;e=nxt[e]){
                int v=to[e];
                if(comp[u]!=comp[v]){ outdeg[comp[u]]++; indeg[comp[v]]++; }
            }
        }
        int src=0, snk=0;
        for(int c=0;c<cc;c++){ if(indeg[c]==0) src++; if(outdeg[c]==0) snk++; }
        printf("%d\n", src>snk?src:snk);
    }
    return 0;
}
