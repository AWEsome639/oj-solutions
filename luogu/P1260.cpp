#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
int main(){
    int n,m;
    if(scanf("%d %d",&n,&m)!=2)return 0;
    vector<vector<pair<int,ll>>> g(n+1);
    for(int i=0;i<m;i++){
        int x,y; ll b;
        if(scanf("%d %d %lld",&x,&y,&b)!=3) return 0;   // T_x - T_y <= b  =>  T_x <= T_y + b, 边 y->x 权 b
        g[y].push_back({x,b});
    }
    // 超级源 0 连所有点（权 0）求最短路（差分约束）
    vector<ll> d(n+1, (ll)4e18);
    vector<char> inq(n+1,0);
    vector<int> cnt(n+1,0);
    queue<int> q;
    d[0]=0; q.push(0); inq[0]=1;
    while(!q.empty()){
        int u=q.front();q.pop();inq[u]=0;
        auto relax=[&](int v,ll w)->bool{
            if(d[v]>d[u]+w){
                d[v]=d[u]+w;
                if(!inq[v]){ q.push(v); inq[v]=1; if(++cnt[v]>n+1) return false; }
            }
            return true;
        };
        if(u==0){ for(int v=1;v<=n;v++) if(!relax(v,0)){ printf("NO SOLUTION\n"); return 0; } }
        else for(auto&e:g[u]) if(!relax(e.first,e.second)){ printf("NO SOLUTION\n"); return 0; }
    }
    // 平移使最小值 = 0
    ll mn=d[1];
    for(int i=2;i<=n;i++) mn=min(mn,d[i]);
    for(int i=1;i<=n;i++) printf("%lld\n", d[i]-mn);
    return 0;
}
