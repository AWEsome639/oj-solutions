#include <bits/stdc++.h>
using namespace std;
int main(){
    int N,P;
    if(scanf("%d %d",&N,&P)!=2) return 0;
    vector<pair<int,int>> it(N);
    for(int i=0;i<N;i++){ int a,b; scanf("%d %d",&a,&b); it[i]={a,b}; }
    sort(it.begin(), it.end(), [](const pair<int,int>&x, const pair<int,int>&y){ return x.first>y.first; });
    vector<long long> dp(P+1, 0);
    long long ans=0;
    for(auto &pr : it){
        int a=pr.first, b=pr.second;
        if(dp[P]>=0) ans=max(ans, dp[P]+b);
        for(int v=P; v>=a; v--) if(dp[v-a]>=0) dp[v]=max(dp[v], dp[v-a]+b);
        for(int v=1; v<=P; v++) dp[v]=max(dp[v], dp[v-1]);
    }
    printf("%lld\n", ans);
    return 0;
}
