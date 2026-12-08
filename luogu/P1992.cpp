#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
int main(){
    int n,m; ll k;
    if(scanf("%d %d %lld",&n,&m,&k)!=3)return 0;
    vector<vector<int>> g(n+1);
    vector<int> indeg(n+1,0);
    for(int i=0;i<m;i++){
        int u,v; if(scanf("%d %d",&u,&v)!=2) return 0;
        g[u].push_back(v); indeg[v]++;
    }
    // 拓扑排序判环
    queue<int> q;
    for(int i=1;i<=n;i++) if(indeg[i]==0) q.push(i);
    int cnt=0;
    while(!q.empty()){
        int u=q.front(); q.pop(); cnt++;
        for(int v:g[u]) if(--indeg[v]==0) q.push(v);
    }
    bool acyclic = (cnt==n);
    if(acyclic){
        printf("Yes\n");
        // 2^k mod 9997
        ll r=1, b=2%9997, e=k;
        while(e){ if(e&1) r=r*b%9997; b=b*b%9997; e>>=1; }
        printf("%lld\n", r%9997);
    } else {
        printf("No\n");
        // k^2 不取模（k ≤ 1e9 ⇒ k² ≤ 1e18 用 long long 够）
        printf("%lld\n", (ll)k*k);
    }
    return 0;
}
