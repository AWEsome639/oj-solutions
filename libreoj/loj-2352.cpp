#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = (ll)4e18;
int main(){
    int n,m;
    scanf("%d %d",&n,&m);
    vector<vector<ll>> d(n+1, vector<ll>(n+1, INF));
    vector<vector<pair<int,int>>> adj(n+1);
    for(int i=1;i<=n;i++) d[i][i]=0;
    for(int i=0;i<m;i++){
        int a,b,w; scanf("%d %d %d",&a,&b,&w);
        if(w<d[a][b]){ d[a][b]=d[b][a]=w; }
        adj[a].push_back({b,w}); adj[b].push_back({a,w});
    }
    for(int k=1;k<=n;k++)
      for(int i=1;i<=n;i++){
        if(d[i][k]>=INF) continue;
        for(int j=1;j<=n;j++){
            if(d[k][j]>=INF) continue;
            ll nd=d[i][k]+d[k][j];
            if(nd<d[i][j]) d[i][j]=nd;
        }
      }
    vector<vector<ll>> c(n+1, vector<ll>(n+1, 0));
    for(int s=1;s<=n;s++){
        vector<int> ord(n);
        for(int i=0;i<n;i++) ord[i]=i+1;
        sort(ord.begin(),ord.end(),[&](int a,int b){ return d[s][a]<d[s][b]; });
        c[s][s]=1;
        for(int u:ord){
            if(c[s][u]==0) continue;
            for(auto& e:adj[u]){
                int v=e.first,w=e.second;
                if(d[s][u]+w==d[s][v]) c[s][v]+=c[s][u];
            }
        }
    }
    for(int v=1;v<=n;v++){
        double ans=0;
        for(int s=1;s<=n;s++){
            if(s==v) continue;
            for(int t=1;t<=n;t++){
                if(t==v||s==t) continue;
                if(d[s][v]+d[v][t]==d[s][t] && c[s][t]>0)
                    ans += (double)c[s][v]*c[v][t]/(double)c[s][t];
            }
        }
        printf("%.3f\n", ans);
    }
    return 0;
}
// Time: O(n^3 + n*m log n), Memory: O(n^2)
