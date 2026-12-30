#include <cstdio>
#include <cstring>
#include <vector>
using namespace std;
const int MAXV = 260;
const int INF = 1000000000;
int N;
int cap[MAXV][MAXV];
int head[MAXV], nxt[200005], to[200005], capp[200005], ecnt;
int level_[MAXV], it[MAXV], q[MAXV];
void addEdge(int u, int v, int c){
    to[ecnt]=v; capp[ecnt]=c; nxt[ecnt]=head[u]; head[u]=ecnt++;
    to[ecnt]=u; capp[ecnt]=0; nxt[ecnt]=head[v]; head[v]=ecnt++;
}
void addUndir(int u,int v,int c){ addEdge(u,v,c); addEdge(v,u,c); }
bool bfs(int s,int t){
    memset(level_, -1, sizeof(level_));
    int qh=0, qt=0; q[qt++]=s; level_[s]=0;
    while(qh<qt){
        int u=q[qh++];
        for(int e=head[u];e!=-1;e=nxt[e]){
            if(capp[e]>0 && level_[to[e]]<0){ level_[to[e]]=level_[u]+1; q[qt++]=to[e]; }
        }
    }
    return level_[t]>=0;
}
int dfs(int u,int t,int f){
    if(u==t) return f;
    for(int &e=it[u]; e!=-1; e=nxt[e]){
        int v=to[e];
        if(capp[e]>0 && level_[v]==level_[u]+1){
            int d=dfs(v,t, f<capp[e]?f:capp[e]);
            if(d>0){ capp[e]-=d; capp[e^1]+=d; return d; }
        }
    }
    return 0;
}
int main(){
    while (scanf("%d", &N) == 1){
        vector<int> M(N), V(N);
        for(int i=0;i<N;i++) scanf("%d", &M[i]);
        for(int i=0;i<N;i++) scanf("%d", &V[i]);
        memset(head, -1, sizeof(head)); ecnt=0;
        int S=N, T=N+1;
        for(int i=0;i<N;i++){
            for(int j=0;j<N;j++){
                int c; scanf("%d", &c);
                if(j>i && c>0){ addUndir(i,j,c); }
            }
        }
        for(int i=0;i<N;i++){ if(M[i]>0) addEdge(S,i,M[i]); if(V[i]>0) addEdge(i,T,V[i]); }
        long long flow=0;
        while(bfs(S,T)){
            for(int i=0;i<=T;i++) it[i]=head[i];
            int f;
            while((f=dfs(S,T,INF))>0) flow+=f;
        }
        printf("%lld\n", flow);
    }
    return 0;
}
