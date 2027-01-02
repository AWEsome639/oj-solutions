#include <bits/stdc++.h>
using namespace std;
const int INF=1000000000;
int main(){
    int N,M;
    if(scanf("%d %d",&N,&M)!=2) return 0;
    vector<vector<int>> g(N);
    for(int i=0;i<M;i++){
        int a,b; scanf("%d %d",&a,&b); --a; --b;
        g[a].push_back(b); g[b].push_back(a);
    }
    int K; scanf("%d",&K);
    vector<int> C(K);
    for(int i=0;i<K;i++){ scanf("%d",&C[i]); --C[i]; }
    vector<vector<int>> dist(K, vector<int>(N, INF));
    vector<int> q(N);
    for(int i=0;i<K;i++){
        int head=0,tail=0;
        dist[i][C[i]]=0; q[tail++]=C[i];
        while(head<tail){
            int u=q[head++];
            for(size_t k=0;k<g[u].size();k++){
                int v=g[u][k];
                if(dist[i][v]==INF){ dist[i][v]=dist[i][u]+1; q[tail++]=v; }
            }
        }
    }
    int full=1<<K;
    vector<vector<int>> dp(full, vector<int>(K, INF));
    for(int i=0;i<K;i++) dp[1<<i][i]=0;
    for(int mask=1;mask<full;mask++){
        for(int i=0;i<K;i++){
            if(dp[mask][i]==INF) continue;
            for(int j=0;j<K;j++){
                if(mask>>j&1) continue;
                if(dist[i][C[j]]==INF) continue;
                int nm=mask|(1<<j);
                int v=dp[mask][i]+dist[i][C[j]];
                if(v<dp[nm][j]) dp[nm][j]=v;
            }
        }
    }
    int ans=INF;
    for(int i=0;i<K;i++) if(dp[full-1][i]<ans) ans=dp[full-1][i];
    if(ans==INF) printf("-1\n"); else printf("%d\n",ans+1);
    return 0;
}
