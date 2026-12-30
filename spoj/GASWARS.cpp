#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
struct Edge{int to,rev;long long cap;};
struct Dinic{
    int n; vector<vector<Edge> > g; vector<int> level, iter;
    void init(int n_){ n=n_; g.assign(n,vector<Edge>()); }
    void add(int u,int v,long long c){
        g[u].push_back((Edge){v,(int)g[v].size(),c});
        g[v].push_back((Edge){u,(int)g[u].size()-1,0});
    }
    bool bfs(int s,int t){
        level.assign(n,-1); level[s]=0; queue<int> q; q.push(s);
        while(!q.empty()){ int u=q.front(); q.pop();
            for(size_t i=0;i<g[u].size();i++){ Edge&e=g[u][i];
                if(e.cap>0 && level[e.to]<0){ level[e.to]=level[u]+1; q.push(e.to); } } }
        return level[t]>=0;
    }
    long long dfs(int u,int t,long long f){
        if(u==t) return f;
        for(int &i=iter[u]; i<(int)g[u].size(); i++){
            Edge &e=g[u][i];
            if(e.cap>0 && level[u]+1==level[e.to]){
                long long d=dfs(e.to,t,min(f,e.cap));
                if(d>0){ e.cap-=d; g[e.to][e.rev].cap+=d; return d; }
            }
        }
        return 0;
    }
    long long flow(int s,int t,long long lim){
        long long res=0;
        while(bfs(s,t)){
            iter.assign(n,0);
            while(true){ long long f=dfs(s,t,lim-res); if(f<=0) break; res+=f; if(res>=lim) return res; }
        }
        return res;
    }
};
int main(){
    int T; if(scanf("%d",&T)!=1) return 0;
    while(T--){
        int n,m,k,l; long long g;
        scanf("%d %d %d %d %lld",&n,&m,&k,&l,&g);
        vector<int> eu(m),ev(m),ec(m);
        vector<int> caps;
        for(int i=0;i<m;i++){ scanf("%d %d %d",&eu[i],&ev[i],&ec[i]); caps.push_back(ec[i]); }
        vector<int> src(k), snk(l);
        for(int i=0;i<k;i++) scanf("%d",&src[i]);
        for(int i=0;i<l;i++) scanf("%d",&snk[i]);
        sort(caps.begin(),caps.end()); caps.erase(unique(caps.begin(),caps.end()),caps.end());
        int S=n+1, TT=n+2;
        // check feasibility with all edges
        Dinic din; din.init(n+3);
        for(int i=0;i<m;i++){ din.add(eu[i],ev[i],ec[i]); din.add(ev[i],eu[i],ec[i]); }
        for(int i=0;i<k;i++) din.add(S,src[i],g);
        for(int i=0;i<l;i++) din.add(snk[i],TT,g);
        if(din.flow(S,TT,g)<g){ printf("-1\n"); continue; }
        int lo=0, hi=(int)caps.size()-1, ans=hi;
        while(lo<=hi){
            int mid=(lo+hi)/2; long long X=caps[mid];
            Dinic d2; d2.init(n+3);
            for(int i=0;i<m;i++) if(ec[i]<=X){ d2.add(eu[i],ev[i],ec[i]); d2.add(ev[i],eu[i],ec[i]); }
            for(int i=0;i<k;i++) d2.add(S,src[i],g);
            for(int i=0;i<l;i++) d2.add(snk[i],TT,g);
            if(d2.flow(S,TT,g)>=g){ ans=mid; hi=mid-1; } else lo=mid+1;
        }
        printf("%lld\n", caps[ans]*100LL);
    }
    return 0;
}
