#include <cstdio>
#include <cstring>
#include <algorithm>
using namespace std;
int C,L,H;
struct Edge{int a,b; int v;};
Edge edges[100005];
bool cmpE(const Edge&x,const Edge&y){return x.v<y.v;}
int fa[3005];
int find(int x){ while(fa[x]!=x){ fa[x]=fa[fa[x]]; x=fa[x]; } return x; }
int head[3005], nxt[6005], to[6005], wgt[6005], ec;
void addE(int u,int v,int w){ to[ec]=v; wgt[ec]=w; nxt[ec]=head[u]; head[u]=ec++; }
int up[13][3005], mx[13][3005], dep[3005];
int main(){
  while(scanf("%d %d %d",&C,&L,&H)==3){
    if(C==-1 && L==-1 && H==-1) break;
    for(int i=0;i<L;i++) scanf("%d %d %d",&edges[i].a,&edges[i].b,&edges[i].v);
    sort(edges, edges+L, cmpE);
    for(int i=1;i<=C;i++) fa[i]=i;
    ec=0;
    for(int i=1;i<=C;i++) head[i]=-1;
    int used=0;
    for(int i=0;i<L && used<C-1;i++){
      int a=find(edges[i].a), b=find(edges[i].b);
      if(a==b) continue;
      fa[a]=b;
      addE(edges[i].a, edges[i].b, edges[i].v);
      addE(edges[i].b, edges[i].a, edges[i].v);
      used++;
    }
    for(int k=0;k<13;k++) for(int i=0;i<=C;i++){ up[k][i]=0; mx[k][i]=0; }
    int stack_[3005], sp=0; bool vis[3005];
    memset(vis,0,sizeof(vis));
    int rootSrc = edges[0].a;
    for(int r=1;r<=C;r++) if(!vis[r]){
      // BFS/DFS
      int qh=0, qt=0; int queue_[3005];
      vis[r]=true; dep[r]=0; up[0][r]=r; mx[0][r]=0;
      queue_[qt++]=r;
      while(qh<qt){
        int u=queue_[qh++];
        for(int e=head[u]; e!=-1; e=nxt[e]){
          int v=to[e];
          if(vis[v]) continue;
          vis[v]=true; dep[v]=dep[u]+1; up[0][v]=u; mx[0][v]=wgt[e];
          queue_[qt++]=v;
        }
      }
    }
    (void)sp; (void)stack_; (void)rootSrc;
    for(int k=1;k<13;k++) for(int v=1;v<=C;v++){
      up[k][v]=up[k-1][ up[k-1][v] ];
      int a=mx[k-1][v], b=mx[k-1][ up[k-1][v] ];
      mx[k][v]= a>b? a : b;
    }
    char outbuf[3000000]; int op=0;
    for(int i=0;i<H;i++){
      int s,t; scanf("%d %d",&s,&t);
      int best=0;
      int u=s,v=t;
      if(dep[u]<dep[v]){ int tmp=u; u=v; v=tmp; }
      int d=dep[u]-dep[v];
      for(int k=0;k<13;k++) if(d&(1<<k)){ if(mx[k][u]>best) best=mx[k][u]; u=up[k][u]; }
      if(u!=v){
        for(int k=12;k>=0;k--){
          if(up[k][u]!=up[k][v]){
            if(mx[k][u]>best) best=mx[k][u];
            if(mx[k][v]>best) best=mx[k][v];
            u=up[k][u]; v=up[k][v];
          }
        }
        if(mx[0][u]>best) best=mx[0][u];
        if(mx[0][v]>best) best=mx[0][v];
      }
      op += sprintf(outbuf+op, i? " %d" : "%d", best);
    }
    outbuf[op]=0;
    printf("%s\n", outbuf);
  }
  return 0;
}
