#include <bits/stdc++.h>
using namespace std;
int N;
vector<long long> W;
vector<vector<int>> ch;
vector<array<long long,3>> dp;

void dfs(int u){
    long long S=0;
    for(int v:ch[u]){ dfs(v); S+=dp[v][0]; }
    long long best1=W[u]+S, best2=-W[u]+S;
    for(int v:ch[u]){
        best1=max(best1, S-dp[v][0]+dp[v][1]);
        best2=max(best2, S-dp[v][0]+dp[v][2]);
    }
    dp[u][1]=best1; dp[u][2]=best2;
    dp[u][0]=max(best1-W[u], best2+W[u]);
}

int main(){
    scanf("%d",&N);
    W.resize(N+1); ch.assign(N+1,{}); dp.assign(N+1,{0,0,0});
    for(int i=1;i<=N;i++) scanf("%lld",&W[i]);
    for(int i=0;i<N-1;i++){int u,v;scanf("%d%d",&u,&v);ch[u].push_back(v);}
    dfs(1);
    printf("%lld\n",dp[1][0]);
    return 0;
}
// Time: O(N), Memory: O(N)
