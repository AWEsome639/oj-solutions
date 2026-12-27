#include <bits/stdc++.h>
using namespace std;
int main(){
    int N;
    while(scanf("%d",&N)==1 && N!=-1){
        vector<pair<int,int>> iv(N);
        for(int i=0;i<N;i++) scanf("%d %d",&iv[i].first,&iv[i].second);
        sort(iv.begin(), iv.end(), [](const pair<int,int>&a, const pair<int,int>&b){
            if(a.second!=b.second) return a.second<b.second;
            return a.first<b.first;
        });
        vector<int> ends(N);
        for(int i=0;i<N;i++) ends[i]=iv[i].second;
        const int MOD=100000000;
        vector<int> dp(N+1,0);
        dp[0]=1;
        for(int i=1;i<=N;i++){
            int s=iv[i-1].first;
            int p=(int)(upper_bound(ends.begin(), ends.end(), s) - ends.begin());
            if(p>i-1) p=i-1;
            dp[i]=(dp[i-1]+dp[p])%MOD;
        }
        int ans=(dp[N]-1+MOD)%MOD;
        printf("%08d\n", ans);
    }
    return 0;
}
