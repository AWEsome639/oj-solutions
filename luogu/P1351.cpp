#include <cstdio>
#include <vector>
#include <algorithm>
using namespace std;
typedef long long ll;
const ll MOD=10007;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<vector<int>> g(n+1);
    for(int i=0;i<n-1;i++){
        int u,v; if(scanf("%d %d",&u,&v)!=2) return 0;
        g[u].push_back(v); g[v].push_back(u);
    }
    vector<ll> w(n+1);
    for(int i=1;i<=n;i++){ if(scanf("%lld",&w[i])!=1) return 0; }
    ll sum=0, mx=0;
    // 距离为 2 的点对：(1) 祖父-孙 (2) 同一父亲的兄弟
    // 统一做法：对每个点 u 作为「中点」，枚举它的两两邻居（即 u 的不同邻点 v1,v2，两者距离 2）
    for(int u=1;u<=n;u++){
        // 所有邻居的权值
        ll s=0, s2=0, m1=0, m2=0;
        for(int v:g[u]){
            ll x=w[v];
            s=(s+x)%MOD; s2=(s2+x*x)%MOD;
            if(x>m1){ m2=m1; m1=x; }
            else if(x>m2) m2=x;
        }
        // 两两组合
        ll pairs = ((s*s%MOD - s2)%MOD+MOD)%MOD;   // 有序对
        sum = (sum + pairs) % MOD;
        if(m2>0) mx=max(mx, m1*m2);
    }
    printf("%lld %lld\n", mx, sum%MOD);
    return 0;
}
