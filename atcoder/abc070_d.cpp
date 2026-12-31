#include <cstdio>
#include <vector>
using namespace std;
int main(){
    int n; scanf("%d",&n);
    vector<vector<pair<int,long long>>> g(n+1);
    for(int i=0;i<n-1;i++){
        int a,b; long long c; scanf("%d %d %lld",&a,&b,&c);
        g[a].push_back({b,c}); g[b].push_back({a,c});
    }
    int q,k; scanf("%d %d",&q,&k);
    vector<long long> dist(n+1,-1);
    vector<int> st; st.push_back(k); dist[k]=0;
    while(!st.empty()){
        int v=st.back(); st.pop_back();
        for(size_t i=0;i<g[v].size();i++){
            int u=g[v][i].first; long long w=g[v][i].second;
            if(dist[u]<0){ dist[u]=dist[v]+w; st.push_back(u); }
        }
    }
    while(q--){
        int x,y; scanf("%d %d",&x,&y);
        printf("%lld\n", dist[x]+dist[y]);
    }
    return 0;
}
