#include <bits/stdc++.h>
using namespace std;

struct Edge{ int u,v,w; bool on; };

int main(){
    int N,M;
    while(scanf("%d %d",&N,&M)==2){
        if(N==0&&M==0) break;
        vector<Edge> es;
        es.reserve(11000);
        vector<vector<int> > adj(N+1);
        for(int i=0;i<M;i++){
            int u,v,w; scanf("%d %d %d",&u,&v,&w);
            Edge e; e.u=u; e.v=v; e.w=w; e.on=true;
            adj[u].push_back((int)es.size());
            es.push_back(e);
        }
        int Q; scanf("%d",&Q);
        const long long INF=1LL<<60;
        vector<long long> dist(N+1);
        vector<int> vis(N+1,0);
        int stamp=0;
        bool dirty=true;
        string buf;
        for(int q=0;q<Q;q++){
            char op[8];
            if(scanf("%s",op)!=1) break;
            if(op[0]=='R'){
                int u,v; scanf("%d %d",&u,&v);
                for(size_t k=0;k<adj[u].size();k++){
                    Edge &e=es[adj[u][k]];
                    if(e.on&&e.v==v){ e.on=false; dirty=true; break; }
                }
            } else if(op[0]=='I'){
                int u,v,w; scanf("%d %d %d",&u,&v,&w);
                Edge e; e.u=u; e.v=v; e.w=w; e.on=true;
                adj[u].push_back((int)es.size());
                es.push_back(e);
                dirty=true;
            } else {
                int v; scanf("%d",&v);
                if(dirty){
                    stamp++;
                    for(int i=1;i<=N;i++) dist[i]=INF;
                    dist[1]=0;
                    priority_queue<pair<long long,int>,vector<pair<long long,int> >,greater<pair<long long,int> > > pq;
                    pq.push(make_pair(0LL,1));
                    while(!pq.empty()){
                        pair<long long,int> tp=pq.top(); pq.pop();
                        int u=tp.second;
                        if(vis[u]==stamp) continue;
                        vis[u]=stamp;
                        long long d=tp.first;
                        for(size_t k=0;k<adj[u].size();k++){
                            const Edge &e=es[adj[u][k]];
                            if(!e.on) continue;
                            if(d+e.w<dist[e.v]){ dist[e.v]=d+e.w; pq.push(make_pair(d+e.w,e.v)); }
                        }
                    }
                    dirty=false;
                }
                printf("%lld\n", dist[v]>=INF ? -1LL : dist[v]);
            }
        }
        printf("\n");
    }
    return 0;
}
