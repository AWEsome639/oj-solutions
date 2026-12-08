#include <cstdio>
#include <vector>
#include <queue>
using namespace std;
typedef long long ll;
int main(){
    int n,A,B;
    if(scanf("%d %d %d",&n,&A,&B)!=3)return 0;
    vector<vector<pair<int,int>>> g(n+1);
    for(int u=1;u<=n;u++){
        int k; if(scanf("%d",&k)!=1) return 0;
        for(int j=0;j<k;j++){
            int v; if(scanf("%d",&v)!=1) return 0;
            g[u].push_back({v, j==0?0:1});   // 默认指向第一条：0 次切换
        }
    }
    const int INF=1<<28;
    vector<int> d(n+1, INF);
    deque<int> dq;
    d[A]=0; dq.push_back(A);
    while(!dq.empty()){
        int u=dq.front(); dq.pop_front();
        for(auto&e:g[u]){
            int v=e.first, w=e.second;
            if(d[v]>d[u]+w){
                d[v]=d[u]+w;
                if(w==0) dq.push_front(v); else dq.push_back(v);
            }
        }
    }
    printf("%d\n", d[B]>=INF? -1 : d[B]);
    return 0;
}
