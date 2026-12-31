#include <bits/stdc++.h>
using namespace std;
static int head[100005],nxt[1000005],to[1000005],ecnt;
static int tin[100005],low[100005],timer_;
static bool isbr[500005];
static int stk[100005],sp;
static int par[100005];
static int uf[100005],sz[100005];
int find(int x){while(uf[x]!=x){uf[x]=uf[uf[x]];x=uf[x];}return x;}
int main(){
    int n,m; if(scanf("%d %d",&n,&m)!=2) return 0;
    for(int i=1;i<=n;i++){head[i]=-1;uf[i]=i;sz[i]=1;}
    ecnt=0;
    for(int i=0;i<m;i++){
        int a,b;scanf("%d %d",&a,&b);
        to[ecnt]=b;nxt[ecnt]=head[a];head[a]=ecnt++;
        to[ecnt]=a;nxt[ecnt]=head[b];head[b]=ecnt++;
    }
    if(n<2){printf("0.00000\n");return 0;}
    timer_=0;
    // iterative tarjan
    sp=0; stk[sp++]=1; tin[1]=low[1]=++timer_; par[1]=-1;
    static int it[100005];
    for(int i=1;i<=n;i++) it[i]=head[i];
    static int pe[100005];
    pe[1]=-1;
    while(sp){
        int v=stk[sp-1];
        if(it[v]!=-1){
            int e=it[v]; it[v]=nxt[e];
            if(e==(pe[v]^1)) continue;
            int u=to[e];
            if(!tin[u]){
                tin[u]=low[u]=++timer_; par[u]=v; pe[u]=e;
                stk[sp++]=u;
            } else if(tin[u]<low[v]) low[v]=tin[u];
        } else {
            sp--;
            int p=par[v];
            if(p!=-1){
                if(low[v]<low[p]) low[p]=low[v];
                if(low[v]>tin[p]) isbr[pe[v]]=true, isbr[pe[v]^1]=true;
            }
        }
    }
    for(int i=0;i<ecnt;i+=2)
        if(!isbr[i]){int a=find(to[i]),b=find(to[i^1]);if(a!=b){if(sz[a]<sz[b])swap(a,b);uf[b]=a;sz[a]+=sz[b];}}
    double tot=(double)n*(n-1)/2.0, same=0;
    static bool seen[100005]; memset(seen,0,sizeof(seen));
    for(int i=1;i<=n;i++){
        int r=find(i);
        if(!seen[r]){seen[r]=true; same+=(double)sz[r]*(sz[r]-1)/2.0;}
    }
    printf("%.5f\n",(tot-same)/tot);
    return 0;
}
