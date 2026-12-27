#include <bits/stdc++.h>
using namespace std;
int main(){
    int tc;
    if(scanf("%d",&tc)!=1) return 0;
    const long long INF = (1LL<<60);
    while(tc--){
        int N,T;
        scanf("%d %d",&N,&T);
        vector<vector<int>> tm(N+1, vector<int>(N+1));
        vector<vector<int>> rk(N+1, vector<int>(N+1));
        for(int i=1;i<=N;i++) for(int j=1;j<=N;j++) scanf("%d",&tm[i][j]);
        for(int i=1;i<=N;i++) for(int j=1;j<=N;j++) scanf("%d",&rk[i][j]);
        vector<vector<long long>> dp(T+1, vector<long long>(N+1, INF));
        typedef tuple<long long,int,int> State;
        priority_queue<State, vector<State>, greater<State>> pq;
        dp[0][1]=0;
        pq.emplace(0LL,0,1);
        while(!pq.empty()){
            auto [risk,t,u]=pq.top(); pq.pop();
            if(risk!=dp[t][u]) continue;
            for(int v=1;v<=N;v++){
                if(v==u) continue;
                int nt=t+tm[u][v];
                if(nt>T) continue;
                long long nr=risk+rk[u][v];
                if(nr<dp[nt][v]){
                    dp[nt][v]=nr;
                    pq.emplace(nr,nt,v);
                }
            }
        }
        long long bestRisk=INF; int bestTime=-1;
        for(int t=0;t<=T;t++){
            if(dp[t][N]<bestRisk){ bestRisk=dp[t][N]; bestTime=t; }
        }
        if(bestRisk>=INF) printf("-1\n");
        else printf("%lld %d\n", bestRisk, bestTime);
    }
    return 0;
}
