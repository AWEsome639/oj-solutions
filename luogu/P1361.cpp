#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
struct E{int to; ll cap; int rev;};
vector<vector<E>> g;
void addEdge(int u,int v,ll c){
    g[u].push_back({v,c,(int)g[v].size()});
    g[v].push_back({u,0,(int)g[u].size()-1});
}
const ll INF=(ll)1<<50;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> a(n+1), b(n+1);
    ll total=0;
    for(int i=1;i<=n;i++){ if(scanf("%lld",&a[i])!=1) return 0; total+=a[i]; }
    for(int i=1;i<=n;i++){ if(scanf("%lld",&b[i])!=1) return 0; total+=b[i]; }
    int m; if(scanf("%d",&m)!=1)return 0;
    // 节点：S=0, T=1, 作物 2..n+1, 组合 从 n+2 起（每个组合用 2 个点）
    int S=0,T=1, base=n+2;
    int N=base+2*m+1;
    g.assign(N,{});
    for(int i=1;i<=n;i++){
        addEdge(S, 1+i, a[i]);
        addEdge(1+i, T, b[i]);
    }
    for(int t=0;t<m;t++){
        int k; ll c1,c2;
        if(scanf("%d %lld %lld",&k,&c1,&c2)!=3) return 0;
        int nA=base+2*t, nB=base+2*t+1;
        total += c1 + c2;
        addEdge(S, nA, c1);
        addEdge(nB, T, c2);
        for(int j=0;j<k;j++){
            int x; if(scanf("%d",&x)!=1) return 0;
            addEdge(nA, 1+x, INF);
            addEdge(1+x, nB, INF);
        }
    }
    // Dinic
    ll flow=0;
    while(true){
        vector<int> lev(N,-1), it(N,0);
        queue<int> q; lev[S]=0; q.push(S);
        while(!q.empty()){
            int u=q.front();q.pop();
            for(auto&e:g[u]) if(e.cap>0 && lev[e.to]<0){ lev[e.to]=lev[u]+1; q.push(e.to); }
        }
        if(lev[T]<0) break;
        // 迭代 DFS
        vector<int> stk; stk.push_back(S);
        while(!stk.empty()){
            int u=stk.back();
            if(u==T){
                // 找路径最小容量
                ll mn=INF;
                for(size_t i=0;i+1<stk.size();i++){
                    int x=stk[i], y=stk[i+1];
                    for(auto&e:g[x]) if(e.to==y && e.cap>0){ mn=min(mn,e.cap); break; }
                }
                for(size_t i=0;i+1<stk.size();i++){
                    int x=stk[i], y=stk[i+1];
                    for(auto&e:g[x]) if(e.to==y && e.cap>0){ e.cap-=mn; g[y][e.rev].cap+=mn; break; }
                }
                flow+=mn;
                stk.clear(); stk.push_back(S);
                continue;
            }
            bool adv=false;
            for(int &i=it[u]; i<(int)g[u].size(); i++){
                E&e=g[u][i];
                if(e.cap>0 && lev[e.to]==lev[u]+1){ stk.push_back(e.to); adv=true; break; }
            }
            if(!adv){ lev[u]=-1; stk.pop_back(); }
        }
    }
    printf("%lld\n", total-flow);
    return 0;
}
