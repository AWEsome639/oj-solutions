#include <bits/stdc++.h>
using namespace std;
int main(){
    int n,m,k;
    if(scanf("%d %d %d",&n,&m,&k)!=3) return 0;
    int V=n*m;
    vector<int> w(V);
    for(int i=0;i<V;i++) scanf("%d",&w[i]);
    vector<int> term(k);
    for(int i=0;i<k;i++){
        int x,y; scanf("%d %d",&x,&y);
        term[i]=(x-1)*m+(y-1);
    }
    vector<vector<int>> adj(V);
    for(int i=0;i<n;i++) for(int j=0;j<m;j++){
        int v=i*m+j;
        if(i>0) adj[v].push_back((i-1)*m+j);
        if(i+1<n) adj[v].push_back((i+1)*m+j);
        if(j>0) adj[v].push_back(i*m+j-1);
        if(j+1<m) adj[v].push_back(i*m+j+1);
    }
    int FULL=1<<k;
    const int INF=1e9;
    vector<vector<int>> dp(FULL, vector<int>(V, INF));
    vector<vector<int>> mergeSub(FULL, vector<int>(V, 0));
    vector<vector<int>> prevV(FULL, vector<int>(V, -1));
    for(int i=0;i<k;i++) dp[1<<i][term[i]]=w[term[i]];
    for(int mask=1; mask<FULL; mask++){
        // merge splits
        for(int v=0;v<V;v++){
            int best=dp[mask][v];
            int bs=mergeSub[mask][v];
            int bp=prevV[mask][v];
            if((mask & (mask-1))!=0){
                for(int sub=(mask-1)&mask; sub>0; sub=(sub-1)&mask){
                    int oth=mask^sub;
                    if(oth==0) continue;
                    if(dp[sub][v]>=INF || dp[oth][v]>=INF) continue;
                    int cand=dp[sub][v]+dp[oth][v]-w[v];
                    if(cand<best){ best=cand; bs=sub; bp=-1; }
                }
            }
            dp[mask][v]=best; mergeSub[mask][v]=bs; prevV[mask][v]=bp;
        }
        // Dijkstra propagation
        priority_queue<pair<int,int>, vector<pair<int,int>>, greater<pair<int,int>>> pq;
        for(int v=0;v<V;v++) if(dp[mask][v]<INF) pq.push({dp[mask][v],v});
        while(!pq.empty()){
            auto [d,v]=pq.top(); pq.pop();
            if(d!=dp[mask][v]) continue;
            for(int to: adj[v]){
                int nd=d+w[to];
                if(nd<dp[mask][to]){
                    dp[mask][to]=nd;
                    prevV[mask][to]=v;
                    mergeSub[mask][to]=0;
                    pq.push({nd,to});
                }
            }
        }
    }
    int bestV=0, ans=INF;
    for(int v=0;v<V;v++) if(dp[FULL-1][v]<ans){ ans=dp[FULL-1][v]; bestV=v; }
    vector<char> chosen(V,0);
    function<void(int,int)> build = [&](int mask,int v){
        chosen[v]=1;
        if((mask & (mask-1))==0){
            if(prevV[mask][v]!=-1) build(mask, prevV[mask][v]);
        } else {
            if(prevV[mask][v]!=-1){
                build(mask, prevV[mask][v]);
            } else {
                int s=mergeSub[mask][v];
                if(s!=0){
                    build(s,v);
                    build(mask^s,v);
                }
            }
        }
    };
    build(FULL-1, bestV);
    printf("%d\n", ans);
    string line;
    for(int i=0;i<n;i++){
        line.clear();
        for(int j=0;j<m;j++) line += chosen[i*m+j] ? 'X' : '.';
        printf("%s\n", line.c_str());
    }
    return 0;
}
