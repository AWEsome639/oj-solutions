#include <cstdio>
#include <vector>
#include <queue>
#include <algorithm>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> p(n);
    for(int i=0;i<n;i++){ if(scanf("%lld",&p[i])!=1) return 0; }
    vector<vector<int>> g(n);
    vector<int> deg(n,0);
    for(int i=0;i<n;i++){
        int u,v; if(scanf("%d %d",&u,&v)!=2) return 0;
        g[u].push_back(v); g[v].push_back(u);
        deg[u]++; deg[v]++;
    }
    double k; if(scanf("%lf",&k)!=1)return 0;
    // 拓扑剥叶，剩下的就是环
    vector<char> onCycle(n,1);
    queue<int> q;
    for(int i=0;i<n;i++) if(deg[i]==1) q.push(i);
    while(!q.empty()){
        int u=q.front(); q.pop();
        onCycle[u]=0;
        for(int v:g[u]) if(onCycle[v]){ if(--deg[v]==1) q.push(v); }
    }
    vector<ll> f0(n,0), f1(n,0);
    vector<int> par(n,-1);
    vector<char> seen(n,0);
    for(int i=0;i<n;i++) if(onCycle[i]) seen[i]=1;
    vector<int> bfs;
    for(int i=0;i<n;i++) if(onCycle[i]) bfs.push_back(i);
    // 从环出发 BFS
    vector<int> nodeOrder;
    for(size_t t=0;t<bfs.size();t++){
        int u=bfs[t];
        for(int v:g[u]) if(!seen[v]){ seen[v]=1; par[v]=u; bfs.push_back(v); nodeOrder.push_back(v); }
    }
    for(int t=(int)nodeOrder.size()-1;t>=0;t--){
        int u=nodeOrder[t];
        f1[u]=p[u]; f0[u]=0;
        for(int w:g[u]) if(par[w]==u){ f1[u]+=f0[w]; f0[u]+=max(f0[w],f1[w]); }
    }
    // 环
    vector<int> ring;
    int start=-1;
    for(int i=0;i<n;i++) if(onCycle[i]){ start=i; break; }
    {
        int prev=-1, cur=start;
        while(true){
            ring.push_back(cur);
            int nxt=-1;
            for(int v:g[cur]) if(onCycle[v] && v!=prev){ nxt=v; break; }
            if(nxt==-1) break;
            // 若下一个回到起点则结束
            if(nxt==start) break;
            prev=cur; cur=nxt;
        }
    }
    int m=ring.size();
    vector<ll> take(m), skip(m);
    for(int i=0;i<m;i++){
        int c=ring[i];
        ll s0=0,s1=p[c];
        for(int v:g[c]) if(!onCycle[v]){ s0+=max(f0[v],f1[v]); s1+=f0[v]; }
        skip[i]=s0; take[i]=s1;
    }
    ll ans=0;
    if(m==1){
        ans=max(skip[0],take[0]);
    } else {
        // 情况 A：环首不选
        const ll NEG=-(ll)4e18;
        ll d0=skip[0], d1=NEG;
        for(int i=1;i<m;i++){
            ll n0=max(d0,d1)+skip[i];
            ll n1=d0+take[i];
            d0=n0; d1=n1;
        }
        ans=max(ans, max(d0,d1));
        // 情况 B：环首必选 ⇒ 环尾不能选，且环第 2 个不能选
        d0=NEG; d1=take[0];
        for(int i=1;i<m;i++){
            ll n0=max(d0,d1)+skip[i];
            ll n1=d0+take[i];
            d0=n0; d1=n1;
        }
        ans=max(ans, d0);
    }
    printf("%.1f\n", ans*k);
    return 0;
}
