#include <bits/stdc++.h>
using namespace std;
struct Dinic{
    struct E{int to; long long cap; int rev;};
    vector<vector<E>> g; vector<int> lv,it;
    Dinic(int n):g(n),lv(n),it(n){}
    void add(int a,int b,long long c){
        g[a].push_back({b,c,(int)g[b].size()});
        g[b].push_back({a,0,(int)g[a].size()-1});
    }
    bool bfs(int s,int t){
        fill(lv.begin(),lv.end(),-1); queue<int> q; lv[s]=0; q.push(s);
        while(!q.empty()){int u=q.front();q.pop(); for(auto&e:g[u]) if(e.cap>0&&lv[e.to]<0){lv[e.to]=lv[u]+1;q.push(e.to);} }
        return lv[t]>=0;
    }
    long long dfs(int u,int t,long long f){
        if(u==t) return f;
        for(int &i=it[u];i<(int)g[u].size();i++){
            E &e=g[u][i];
            if(e.cap>0&&lv[e.to]==lv[u]+1){
                long long d=dfs(e.to,t,min(f,e.cap));
                if(d>0){ e.cap-=d; g[e.to][e.rev].cap+=d; return d; }
            }
        }
        return 0;
    }
    long long flow(int s,int t){
        long long r=0;
        while(bfs(s,t)){ fill(it.begin(),it.end(),0); long long f; while((f=dfs(s,t,(long long)4e18))>0) r+=f; }
        return r;
    }
};
int main(){
    int N,G,E; if(!(cin>>N>>G>>E)) return 0;
    vector<int> p(G);
    for(int i=0;i<G;i++) cin>>p[i];
    int SINK=2*N;
    Dinic d(2*N+1);
    const long long INF=1000000000LL;
    // Changing a password only stops that person from VIEWING; messages can still be
    // relayed through her, so every vertex keeps infinite transit capacity. Blocking a
    // marked girl is a single unit-capacity arc straight to the sink.
    for(int v=0;v<N;v++) d.add(2*v,2*v+1,INF);
    for(int i=0;i<E;i++){
        int a,b; cin>>a>>b;
        d.add(2*a+1,2*b,1);
        d.add(2*b+1,2*a,1);
    }
    for(int i=0;i<G;i++) d.add(2*p[i]+1,SINK,1);
    cout<<d.flow(2*0,SINK)<<"\n";
    return 0;
}
