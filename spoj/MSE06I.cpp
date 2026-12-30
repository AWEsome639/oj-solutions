#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
struct E{int to,cap,cost,rev;};
int main(){
    int N,M,cas=0;
    while(scanf("%d %d",&N,&M)==2){
        if(N==0&&M==0) break;
        cas++;
        int V=2*N;
        vector<vector<E>> g(V);
        auto add=[&](int u,int v,int cap,int cost){
            g[u].push_back({v,cap,cost,(int)g[v].size()});
            g[v].push_back({u,0,-cost,(int)g[u].size()-1});
        };
        for(int i=0;i<N;i++) add(2*i,2*i+1,(i==0||i==N-1)?2:1,0);
        for(int k=0;k<M;k++){
            int i,j,v; scanf("%d %d %d",&i,&j,&v);
            add(2*i+1,2*j,1,v);
        }
        int s=2*0+1, t=2*(N-1);
        long long total=0; int flow=0;
        while(flow<2){
            vector<int> dist(V,1e9), inq(V,0), pe(V,-1), pv(V,-1);
            queue<int> q; dist[s]=0; q.push(s); inq[s]=1;
            while(!q.empty()){
                int u=q.front(); q.pop(); inq[u]=0;
                for(int i=0;i<(int)g[u].size();i++){
                    E &e=g[u][i];
                    if(e.cap>0 && dist[e.to]>dist[u]+e.cost){
                        dist[e.to]=dist[u]+e.cost; pv[e.to]=u; pe[e.to]=i;
                        if(!inq[e.to]){inq[e.to]=1;q.push(e.to);}
                    }
                }
            }
            if(dist[t]>=1e9) break;
            int d=2-flow;
            for(int v=t;v!=s;v=pv[v]) d=min(d,g[pv[v]][pe[v]].cap);
            for(int v=t;v!=s;v=pv[v]){ E &e=g[pv[v]][pe[v]]; e.cap-=d; g[v][e.rev].cap+=d; }
            flow+=d; total+=(long long)d*dist[t];
        }
        if(flow<2) printf("Instance #%d: Not possible\n",cas);
        else printf("Instance #%d: %lld\n",cas,total);
    }
    return 0;
}
