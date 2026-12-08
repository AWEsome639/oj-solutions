#include <cstdio>
#include <vector>
#include <queue>
#include <cstring>
using namespace std;
struct Edge{int to,cap,rev;};
vector<vector<Edge>> g;
void addEdge(int u,int v,int c){
    g[u].push_back({v,c,(int)g[v].size()});
    g[v].push_back({u,0,(int)g[u].size()-1});
}
int main(){
    int n1,n2,n3;
    if(scanf("%d %d %d",&n1,&n2,&n3)!=3)return 0;
    // 节点：source=0, answer=1..n3, book_in=n3+1..n3+n1, book_out=n3+n1+1..n3+2*n1, exercise=.., sink
    int S=0;
    int ansBase=1;                    // 1..n3
    int bin=ansBase+n3;               // book_in
    int bout=bin+n1;                  // book_out
    int ex=bout+n1;                   // exercise
    int T=ex+n2;
    int N=T+1;
    g.assign(N,{});
    for(int i=1;i<=n3;i++) addEdge(S, ansBase+i-1, 1);
    for(int i=1;i<=n1;i++){
        addEdge(bin+i-1, bout+i-1, 1);           // 书只能选一次
    }
    for(int j=1;j<=n2;j++) addEdge(ex+j-1, T, 1);
    int M1; if(scanf("%d",&M1)!=1)return 0;
    for(int i=0;i<M1;i++){
        int x,y; if(scanf("%d %d",&x,&y)!=2) return 0;   // 书 x、练习 y
        addEdge(bout+x-1, ex+y-1, 1);
    }
    int M2; if(scanf("%d",&M2)!=1)return 0;
    for(int i=0;i<M2;i++){
        int x,y; if(scanf("%d %d",&x,&y)!=2) return 0;   // 书 x、答案 y
        addEdge(ansBase+y-1, bin+x-1, 1);
    }
    // Dinic
    int flow=0;
    while(true){
        vector<int> lev(N,-1), it(N,0);
        queue<int> q; lev[S]=0; q.push(S);
        while(!q.empty()){
            int u=q.front();q.pop();
            for(auto&e:g[u]) if(e.cap>0 && lev[e.to]<0){ lev[e.to]=lev[u]+1; q.push(e.to); }
        }
        if(lev[T]<0) break;
        function<int(int,int)> dfs=[&](int u,int f)->int{
            if(u==T) return f;
            for(int &i=it[u]; i<(int)g[u].size(); i++){
                Edge&e=g[u][i];
                if(e.cap>0 && lev[u]<lev[e.to]){
                    int d=dfs(e.to, min(f,e.cap));
                    if(d>0){ e.cap-=d; g[e.to][e.rev].cap+=d; return d; }
                }
            }
            return 0;
        };
        while(int f=dfs(S,1<<30)) flow+=f;
    }
    printf("%d\n", flow);
    return 0;
}
