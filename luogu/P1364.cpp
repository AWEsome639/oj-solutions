#include <cstdio>
#include <vector>
#include <queue>
#include <cstdlib>
using namespace std;
typedef long long ll;
int main(){
    int n; if(scanf("%d",&n)!=1)return 0;
    vector<ll> w(n+1);
    vector<vector<int>> g(n+1);
    for(int i=1;i<=n;i++){
        int u,v;
        if(scanf("%lld %d %d",&w[i],&u,&v)!=3) return 0;
        if(u){ g[i].push_back(u); g[u].push_back(i); }
        if(v){ g[i].push_back(v); g[v].push_back(i); }
    }
    const ll INF=(ll)4e18;
    ll best=INF;
    // 对每个点 BFS 求距离，累加 w*dist
    for(int s=1;s<=n;s++){
        vector<int> d(n+1,-1);
        queue<int> q; q.push(s); d[s]=0;
        while(!q.empty()){
            int u=q.front();q.pop();
            for(int v:g[u]) if(d[v]<0){ d[v]=d[u]+1; q.push(v); }
        }
        ll sum=0;
        for(int i=1;i<=n;i++) if(d[i]>0) sum += w[i]*d[i];
        if(sum<best) best=sum;
    }
    printf("%lld\n", best);
    return 0;
}
