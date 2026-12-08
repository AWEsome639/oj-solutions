#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
int n,m;
int adjmask[18];
vector<int> tr[18];
int par[18], order[18], ordn;
ull f[18][18];
int main(){
    if(scanf("%d %d",&n,&m)!=2) return 0;
    for(int i=0;i<m;i++){ int u,v; scanf("%d %d",&u,&v); u--; v--; adjmask[u]|=1<<v; adjmask[v]|=1<<u; }
    for(int i=0;i<n-1;i++){ int u,v; scanf("%d %d",&u,&v); u--; v--; tr[u].push_back(v); tr[v].push_back(u); }
    if(n==1){ printf("1\n"); return 0; }
    // BFS from 0
    ordn=0;
    { queue<int> q; q.push(0); par[0]=-1; order[ordn++]=0; 
      while(!q.empty()){ int u=q.front(); q.pop(); for(int v: tr[u]) if(v!=par[u]){ par[v]=u; order[ordn++]=v; q.push(v);} } }
    ull ans=0;
    int full=1<<n;
    ull sumroot[18];
    for(int mask=1; mask<full; mask++){
        for(int idx=ordn-1; idx>=0; idx--){
            int u=order[idx];
            // children = nodes v with par[v]==u; those appear later in order
            // compute f[u][v]
            for(int v=0; v<n; v++){
                if(!((mask>>v)&1)) continue;
                ull prod=1;
                for(int c: tr[u]) if(par[c]==u){
                    ull s=0;
                    int bm = mask & adjmask[v];
                    while(bm){ int w=__builtin_ctz(bm); bm&=bm-1; s += f[c][w]; }
                    prod *= s;
                }
                f[u][v]=prod;
            }
        }
        int root=order[0];
        ull tot=0;
        { int bm=mask; while(bm){ int v=__builtin_ctz(bm); bm&=bm-1; tot += f[root][v]; } }
        int pc=__builtin_popcount(mask);
        if(((n-pc)&1)) ans -= tot; else ans += tot;
    }
    printf("%llu\n",ans);
    return 0;
}
